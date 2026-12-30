#define NOMINMAX
#include <windows.h>
#include <wincodec.h>

#include "imagePatch.h"

#include <cstring>

namespace {

// Libère un objet COM en sortant de la fonction.
template <class T> struct Com {
    T *p = nullptr;
    ~Com() { if (p) p->Release(); }
    T *operator->() const { return p; }
};

IWICImagingFactory *factory() { // une fois pour toutes ; rendu au système à la fin du lanceur
    static IWICImagingFactory *f = [] {
        IWICImagingFactory *made = nullptr;
        const HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (FAILED(init) && init != RPC_E_CHANGED_MODE) return made;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory,
                                    reinterpret_cast<void **>(&made)))) made = nullptr;
        return made;
    }();
    return f;
}

// Lit une image à la taille w x h, en R G B A (couleurs non multipliées par la transparence).
bool load_frame(IWICImagingFactory *f, IWICBitmapDecoder *decoder, const std::string &shown, int w, int h, Image &out, std::string &note, std::string &why) {
    Com<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, &frame.p))) return why = "image " + shown + " illisible", false;
    UINT fw = 0, fh = 0;
    if (FAILED(frame->GetSize(&fw, &fh)) || !fw || !fh) return why = "image " + shown + " illisible", false;

    IWICBitmapSource *source = frame.p;
    Com<IWICFormatConverter> multiplied, straight;
    Com<IWICBitmapScaler> scaler;
    if (static_cast<int>(fw) != w || static_cast<int>(fh) != h) {
        // réduire des couleurs multipliées par la transparence : pas de liseré autour des formes
        if (FAILED(f->CreateFormatConverter(&multiplied.p)) ||
            FAILED(multiplied->Initialize(source, GUID_WICPixelFormat32bppPRGBA, WICBitmapDitherTypeNone, nullptr, 0,
                                          WICBitmapPaletteTypeCustom)) ||
            FAILED(f->CreateBitmapScaler(&scaler.p)) ||
            FAILED(scaler->Initialize(multiplied.p, static_cast<UINT>(w), static_cast<UINT>(h), WICBitmapInterpolationModeFant)))
            return why = "image " + shown + " : changement de taille impossible", false;
        source = scaler.p;
        note = shown + " mis de " + std::to_string(fw) + "x" + std::to_string(fh) + " à " + std::to_string(w) + "x" + std::to_string(h);
    }
    out.w = w, out.h = h;
    out.rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4, 0);
    if (FAILED(f->CreateFormatConverter(&straight.p)) ||
        FAILED(straight->Initialize(source, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0,
                                    WICBitmapPaletteTypeCustom)) ||
        FAILED(straight->CopyPixels(nullptr, static_cast<UINT>(w * 4), static_cast<UINT>(out.rgba.size()), out.rgba.data())))
        return why = "image " + shown + " : conversion impossible", false;
    return true;
}

} // namespace

bool image_load(const std::filesystem::path &path, int w, int h, Image &out, std::string &note, std::string &why) {
    IWICImagingFactory *f = factory();
    if (!f) return why = "lecture des images indisponible (WIC)", false;
    std::error_code ec;
    const std::u8string name = path.filename().u8string();
    const std::string shown(name.begin(), name.end());
    if (!std::filesystem::is_regular_file(path, ec)) return why = "image " + shown + " introuvable", false;
    Com<IWICBitmapDecoder> decoder;
    if (FAILED(f->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder.p)))
        return why = "image " + shown + " illisible", false;
    return load_frame(f, decoder.p, shown, w, h, out, note, why);
}

bool image_load(const unsigned char *data, size_t size, int w, int h, Image &out, std::string &why) {
    IWICImagingFactory *f = factory();
    if (!f) return why = "lecture des images indisponible (WIC)", false;
    Com<IWICStream> stream; // libéré après le décodeur
    Com<IWICBitmapDecoder> decoder;
    if (FAILED(f->CreateStream(&stream.p)) || FAILED(stream->InitializeFromMemory(const_cast<unsigned char *>(data), static_cast<DWORD>(size))) ||
        FAILED(f->CreateDecoderFromStream(stream.p, nullptr, WICDecodeMetadataCacheOnDemand, &decoder.p))) return why = "image intégrée illisible", false;
    std::string note;
    return load_frame(f, decoder.p, "intégrée", w, h, out, note, why);
}

bool image_patch(Bytes &xi, const std::filesystem::path &png, ImageArea area, std::string &note, std::string &why) {
    Image image, piece;
    if (!imgc_decode(xi, image)) return why = "ce n'est pas une image du jeu lisible", false;
    if (!area.w) area.w = image.w - area.x;
    if (!area.h) area.h = image.h - area.y;
    if (area.x < 0 || area.y < 0 || area.w <= 0 || area.h <= 0 || area.x + area.w > image.w || area.y + area.h > image.h)
        return why = "la zone sort de l'image du jeu (" + std::to_string(image.w) + "x" + std::to_string(image.h) + ")", false;
    if (!image_load(png, area.w, area.h, piece, note, why)) return false;
    for (int y = 0; y < area.h; ++y)
        std::memcpy(&image.rgba[(static_cast<size_t>(area.y + y) * static_cast<size_t>(image.w) + static_cast<size_t>(area.x)) * 4],
                    &piece.rgba[static_cast<size_t>(y) * static_cast<size_t>(area.w) * 4], static_cast<size_t>(area.w) * 4);
    Bytes made;
    if (!imgc_encode(xi, image, made, why)) return false;
    xi.swap(made);
    return true;
}
