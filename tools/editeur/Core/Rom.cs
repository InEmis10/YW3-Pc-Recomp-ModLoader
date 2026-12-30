using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace YokaiWatch3Editor.Core;

/// La ROM du jeu, lue par yw3_rom.dll (le même code que le chargeur de mods). Lecture seule.
public static class Rom
{
    [DllImport("yw3_rom.dll")] static extern void yw3_free(IntPtr data);
    [DllImport("yw3_rom.dll", CharSet = CharSet.Unicode)]
    static extern int yw3_rom_open(string jeu, string rom, string journal, out IntPtr data, out int taille);
    [DllImport("yw3_rom.dll")]
    static extern int yw3_rom_read([MarshalAs(UnmanagedType.LPUTF8Str)] string chemin, out IntPtr data, out int taille);
    [DllImport("yw3_rom.dll")] static extern int yw3_pck_names(byte[] pck, int n, out IntPtr data, out int taille);
    [DllImport("yw3_rom.dll")]
    static extern int yw3_pck_read(byte[] pck, int n, [MarshalAs(UnmanagedType.LPUTF8Str)] string nom, out IntPtr data, out int taille);

    [DllImport("yw3_rom.dll")] static extern int yw3_unpack(byte[] b, int n, out IntPtr data, out int taille);
    [DllImport("yw3_rom.dll")] static extern int yw3_pack(byte[] b, int n, out IntPtr data, out int taille);
    [DllImport("yw3_rom.dll")] static extern int yw3_image(byte[] xi, int n, out int w, out int h, out IntPtr data, out int taille);

    public static string Chemin { get; private set; } = "";
    /// Tous les fichiers des archives du jeu, triés.
    public static string[] Fichiers { get; private set; } = [];
    public static bool Ouverte => Fichiers.Length > 0;

    static byte[]? Prendre(int ok, IntPtr data, int taille)
    {
        if (ok == 0) return null;
        var b = new byte[taille];
        Marshal.Copy(data, b, 0, taille);
        yw3_free(data);
        return b;
    }

    static string[] Lignes(byte[]? b) =>
        b == null ? [] : Encoding.UTF8.GetString(b).Split('\n', StringSplitOptions.RemoveEmptyEntries);

    /// Une seule fois par lancement. null si tout va bien, sinon ce qui manque.
    public static string? Ouvrir(string jeu)
    {
        string txt = Path.Combine(jeu, "Data", "LastGame.txt");
        if (!File.Exists(txt)) return $"Pas de Data\\LastGame.txt dans « {jeu} » : lance le jeu une fois, ou choisis un autre dossier.";
        string rom = (File.ReadLines(txt).FirstOrDefault() ?? "").Trim();
        if (!File.Exists(rom)) return $"La ROM indiquée par LastGame.txt est introuvable : {rom}";
        try
        {
            int ok = yw3_rom_open(jeu, rom, Path.Combine(AppContext.BaseDirectory, "editeur.log"), out var data, out int n);
            Fichiers = Lignes(Prendre(ok, data, n));
        }
        catch (DllNotFoundException) { return "yw3_rom.dll est absent à côté de YokaiWatch3Editor.exe : recompile la cible « editeur »."; }
        if (!Ouverte) return $"ROM illisible : {rom} (détails dans editeur.log)";
        Chemin = rom;
        return null;
    }

    public static byte[]? Lire(string chemin) => Prendre(yw3_rom_read(chemin, out var d, out int n), d, n);

    /// Un bloc compressé de Level-5.
    public static byte[]? Decompresser(byte[] b) => Prendre(yw3_unpack(b, b.Length, out var d, out int n), d, n);

    /// L'inverse. Laissé tel quel (avec son en-tête) s'il ne rétrécit pas.
    public static byte[]? Compresser(byte[] b) => Prendre(yw3_pack(b, b.Length, out var d, out int n), d, n);

    /// Une image .xi, prête à être affichée dans n'importe quel fil. null : illisible.
    public static BitmapSource? Image(byte[] xi)
    {
        if (Prendre(yw3_image(xi, xi.Length, out int w, out int h, out var d, out int n), d, n) is not { } p || w <= 0 || h <= 0) return null;
        for (int i = 0; i + 3 < p.Length; i += 4) (p[i], p[i + 2]) = (p[i + 2], p[i]); // WPF : B G R A
        var im = BitmapSource.Create(w, h, 96, 96, PixelFormats.Bgra32, null, p, w * 4);
        im.Freeze();
        return im;
    }

    public static string[] NomsPck(byte[] pck) => Lignes(Prendre(yw3_pck_names(pck, pck.Length, out var d, out int n), d, n));

    public static byte[]? LirePck(byte[] pck, string nom) =>
        Prendre(yw3_pck_read(pck, pck.Length, nom, out var d, out int n), d, n);
}
