using System.Globalization;
using System.Windows;
using System.Windows.Input;
using System.Windows.Media;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Un point dessiné : une chose du jeu, ou un placement du mod.
public sealed record Repere(Genre Genre, string Titre, double X, double Y, double Z, double? Angle, double Rayon, ElementJeu? Jeu, Placement? Pose);

/// La carte vue de dessus : molette pour zoomer, glisser le fond pour se déplacer, glisser un placement pour le bouger.
public sealed class CarteVue : FrameworkElement
{
    Carte? carte;
    double k = 0.3;              // pixels d'écran par unité du jeu
    Point origine;               // où est le point (0, 0) du jeu à l'écran
    List<Repere> reperes = [];
    Repere? survol;
    Placement? glisse;           // placement en cours de déplacement
    Vector prise;                // de la souris au centre du placement
    Point appui, avant;
    bool panoramique, bouge;
    string? ajout;

    public event Action<Repere?>? Choisi;
    public event Action<Placement, double, double>? Deplace;
    public event Action<double, double>? Pose;     // clic pendant un ajout
    public event Action<double, double>? Position; // la souris bouge
    public event Action<Repere>? Ouvert;           // double-clic

    /// Ce que le prochain clic pose ; null : rien.
    public string? Ajout { get => ajout; set { ajout = value; Cursor = value == null ? null : Cursors.Cross; } }
    public bool Relief { get => relief; set { relief = value; InvalidateVisual(); } }
    bool relief;

    static Brush B(string c) { var b = (Brush)new BrushConverter().ConvertFromString(c)!; b.Freeze(); return b; }
    static readonly Brush fond = B("#1E2126"), blanc = B("#FFFFFF"), noir = B("#CC000000"), sol = B("#4A5568"), solVoile = B("#557CC4FF"), zone = B("#40FF8080");
    static readonly Pen contour = Fixe(new Pen(B("#E0101010"), 1.5)), choisi = Fixe(new Pen(B("#FFC857"), 3)), bordZone = Fixe(new Pen(B("#FF8080"), 2));
    static Pen Fixe(Pen p) { p.Freeze(); return p; }
    public static Brush Couleur(Genre g) => couleurs[g];
    static readonly Dictionary<Genre, Brush> couleurs = new()
    {
        [Genre.YokaiJeu] = B("#8E7CC3"), [Genre.HumainJeu] = B("#6FA8DC"), [Genre.CoffreJeu] = B("#C9A227"), [Genre.Passage] = B("#4DD0E1"),
        [Genre.Personnage] = B("#7BD88F"), [Genre.Zone] = B("#FF8080"), [Genre.Coffre] = B("#FFB74D"),
    };

    /// Le placement ou l'élément du jeu entouré.
    public Repere? Selection { get => selection; set { selection = value; InvalidateVisual(); } }
    Repere? selection;

    public CarteVue()
    {
        ClipToBounds = true;
        Focusable = true;
        SizeChanged += (_, e) => { if (e.PreviousSize.Width < 1) Ajuster(); };
    }

    public void Montrer(Carte? c)
    {
        carte = c;
        reperes = [];
        (survol, selection, glisse) = (null, null, null);
        Ajuster();
    }

    /// Les derniers sont au-dessus.
    public void Reperes(List<Repere> l)
    {
        reperes = l;
        survol = null;
        InvalidateVisual();
    }

    /// Toute la carte dans la fenêtre.
    public void Ajuster()
    {
        if (carte != null && ActualWidth > 10 && ActualHeight > 10)
        {
            var b = carte.Bornes;
            k = Math.Min(ActualWidth / b.Width, ActualHeight / b.Height) * 0.96;
            origine = new Point(ActualWidth / 2 - (b.X + b.Width / 2) * k, ActualHeight / 2 - (b.Y + b.Height / 2) * k);
        }
        InvalidateVisual();
    }

    public void Centrer(double x, double z)
    {
        if (ActualWidth < 10) return;
        k = Math.Max(k, 0.8);
        origine = new Point(ActualWidth / 2 - x * k, ActualHeight / 2 - z * k);
        InvalidateVisual();
    }

    Point Ecran(double x, double z) => new(origine.X + x * k, origine.Y + z * k);
    Point Monde(Point p) => new((p.X - origine.X) / k, (p.Y - origine.Y) / k);

    // --- dessin --------------------------------------------------------------------------------------------
    static double Taille(Repere r) => r.Pose != null ? 9 : 6;

    protected override void OnRender(DrawingContext d)
    {
        d.DrawRectangle(fond, null, new Rect(RenderSize)); // reçoit aussi la souris
        if (carte == null) return;
        if (carte.Image is { } im)
        {
            RenderOptions.SetBitmapScalingMode(this, k * carte.Echelle > 1.5 ? BitmapScalingMode.NearestNeighbor : BitmapScalingMode.HighQuality);
            d.DrawImage(im, new Rect(Ecran(carte.Bornes.X, carte.Bornes.Y), new Size(im.PixelWidth * carte.Echelle * k, im.PixelHeight * carte.Echelle * k)));
        }
        if (relief || carte.Image == null)
        {
            d.PushTransform(new MatrixTransform(k, 0, 0, k, origine.X, origine.Y));
            if (carte.Sols != null) d.DrawGeometry(carte.Image == null ? sol : solVoile, null, carte.Sols);
            if (carte.Murs != null) d.DrawGeometry(null, new Pen(blanc, 1 / k), carte.Murs);
            d.Pop();
        }
        foreach (var r in reperes) Dessiner(d, r);
        if (selection != null) Etiquette(d, selection);
        if (survol != null && survol != selection) Etiquette(d, survol);
    }

    void Dessiner(DrawingContext d, Repere r)
    {
        Point c = Ecran(r.X, r.Z);
        double t = Taille(r);
        if (r.Rayon > 0) d.DrawEllipse(zone, bordZone, c, r.Rayon * k, r.Rayon * k);
        if (c.X < -40 || c.Y < -40 || c.X > ActualWidth + 40 || c.Y > ActualHeight + 40) return;
        if (r.Angle is { } a && r.Genre != Genre.CoffreJeu) // un trait vers où il regarde
        {
            double rad = a * Math.PI / 180;
            var bout = new Point(c.X + Math.Sin(rad) * (t + 9), c.Y + Math.Cos(rad) * (t + 9));
            d.DrawLine(new Pen(noir, 5), c, bout);
            d.DrawLine(new Pen(couleurs[r.Genre], 3), c, bout);
        }
        if (Meme(r, selection)) d.DrawEllipse(null, choisi, c, t + 4, t + 4);
        if (r.Genre is Genre.Coffre or Genre.CoffreJeu) d.DrawRectangle(couleurs[r.Genre], contour, new Rect(c.X - t, c.Y - t * 0.8, t * 2, t * 1.6));
        else if (r.Genre == Genre.Passage) d.DrawGeometry(couleurs[r.Genre], contour, Losange(c, t + 1));
        else d.DrawEllipse(couleurs[r.Genre], contour, c, t, t);
    }

    static Geometry Losange(Point c, double t)
    {
        var g = new StreamGeometry();
        using (var o = g.Open())
        {
            o.BeginFigure(new Point(c.X, c.Y - t), true, true);
            o.PolyLineTo([new Point(c.X + t, c.Y), new Point(c.X, c.Y + t), new Point(c.X - t, c.Y)], true, false);
        }
        return g;
    }

    void Etiquette(DrawingContext d, Repere r)
    {
        var texte = new FormattedText(r.Titre, CultureInfo.CurrentCulture, FlowDirection.LeftToRight, new Typeface("Segoe UI"), 13, blanc, VisualTreeHelper.GetDpi(this).PixelsPerDip) { MaxTextWidth = 320, MaxLineCount = 2 };
        Point c = Ecran(r.X, r.Z);
        double x = Math.Clamp(c.X - texte.Width / 2, 4, Math.Max(4, ActualWidth - texte.Width - 8)), y = c.Y - texte.Height - 20;
        if (y < 4) y = c.Y + 20;
        d.DrawRoundedRectangle(noir, null, new Rect(x - 6, y - 3, texte.Width + 12, texte.Height + 6), 4, 4);
        d.DrawText(texte, new Point(x, y));
    }

    // --- souris ----------------------------------------------------------------------------------------------
    public static bool Meme(Repere? a, Repere? b) => a != null && b != null && (a.Pose != null ? a.Pose == b.Pose : b.Pose == null && a.Jeu == b.Jeu);

    /// Le repère sous la souris ; ceux du mod d'abord. `suivant` : le prochain de ceux qui se recouvrent.
    Repere? Sous(Point p, bool suivant = false)
    {
        var l = reperes.Where(r => (Ecran(r.X, r.Z) - p).Length <= Taille(r) + 4)
            .OrderBy(r => r.Pose == null).ThenBy(r => (Ecran(r.X, r.Z) - p).Length).ToList();
        if (l.Count == 0) return null;
        int i = suivant ? l.FindIndex(r => Meme(r, selection)) : -1;
        return l[(i + 1) % l.Count];
    }

    protected override void OnMouseDown(MouseButtonEventArgs e)
    {
        Focus();
        appui = avant = e.GetPosition(this);
        bouge = false;
        if (e.ChangedButton == MouseButton.Left)
        {
            if (carte == null) return;
            if (ajout != null)
            {
                Point m = Monde(appui);
                Pose?.Invoke(m.X, m.Y);
                return;
            }
            var dessous = Sous(appui);
            if (e.ClickCount == 2 && dessous != null) { Ouvert?.Invoke(dessous); return; }
            // un repère déjà choisi garde la main, même recouvert par un autre
            if (selection?.Pose is { } s && (Ecran(selection.X, selection.Z) - appui).Length <= Taille(selection) + 4) glisse = s;
            else glisse = dessous?.Pose;
            if (glisse != null) prise = Ecran(glisse.X, glisse.Z) - appui;
        }
        else if (e.ChangedButton is not (MouseButton.Right or MouseButton.Middle)) return;
        panoramique = glisse == null;
        CaptureMouse();
    }

    protected override void OnMouseMove(MouseEventArgs e)
    {
        Point p = e.GetPosition(this);
        if (carte != null)
        {
            Point m = Monde(p);
            Position?.Invoke(m.X, m.Y);
        }
        if (IsMouseCaptured)
        {
            if (!bouge && (p - appui).Length < 4) return; // un clic qui tremble n'est pas un déplacement
            bouge = true;
            if (glisse != null)
            {
                Point m = Monde(p + prise);
                Deplace?.Invoke(glisse, m.X, m.Y);
            }
            else if (panoramique)
            {
                origine += p - avant;
                InvalidateVisual();
            }
            avant = p;
            return;
        }
        var s = Sous(p);
        if (Meme(s, survol) || s == null && survol == null) return;
        survol = s;
        if (ajout == null) Cursor = s == null ? null : Cursors.Hand;
        InvalidateVisual();
    }

    protected override void OnMouseUp(MouseButtonEventArgs e)
    {
        if (!IsMouseCaptured) return;
        bool clic = !bouge && e.ChangedButton == MouseButton.Left;
        var tenu = glisse;
        (glisse, panoramique) = (null, false);
        ReleaseMouseCapture();
        if (clic) Choisi?.Invoke(Sous(appui, true));
        else if (tenu != null) Choisi?.Invoke(reperes.Find(r => r.Pose == tenu));
    }

    protected override void OnLostMouseCapture(MouseEventArgs e) => (glisse, panoramique) = (null, false);

    protected override void OnMouseLeave(MouseEventArgs e)
    {
        if (survol == null) return;
        survol = null;
        InvalidateVisual();
    }

    protected override void OnMouseWheel(MouseWheelEventArgs e)
    {
        Point p = e.GetPosition(this), m = Monde(p);
        k = Math.Clamp(k * Math.Pow(1.2, e.Delta / 120.0), 0.02, 40);
        origine = new Point(p.X - m.X * k, p.Y - m.Y * k); // le point sous la souris ne bouge pas
        InvalidateVisual();
        e.Handled = true;
    }
}
