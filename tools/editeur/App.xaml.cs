using System.IO;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor;

public partial class App : Application
{
    [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr fenetre, int attribut, ref int valeur, int taille);

    protected override void OnStartup(StartupEventArgs e)
    {
        base.OnStartup(e);
        // barre de titre sombre pour toutes les fenêtres (Windows 10 la laisse blanche)
        EventManager.RegisterClassHandler(typeof(Window), FrameworkElement.LoadedEvent, new RoutedEventHandler((f, _) =>
        {
            int oui = 1;
            DwmSetWindowAttribute(new WindowInteropHelper((Window)f).Handle, 20, ref oui, sizeof(int)); // DWMWA_USE_IMMERSIVE_DARK_MODE
        }));
        // une erreur imprévue ne doit pas fermer l'éditeur avec du travail dedans
        DispatcherUnhandledException += (_, x) =>
        {
            try { File.AppendAllText(Path.Combine(AppContext.BaseDirectory, "editeur.log"), $"{DateTime.Now:HH:mm:ss} {x.Exception}\n"); }
            catch (Exception io) when (io is IOException or UnauthorizedAccessException) { }
            MessageBox.Show($"{x.Exception.Message}\n\nDétails dans editeur.log.", "Erreur", MessageBoxButton.OK, MessageBoxImage.Error);
            x.Handled = true;
        };
        try
        {
            Reglages.Charger(e.Args);
            Champs.Charger();
            Expr.Charger();
            XqTexte.Charger();
        }
        catch (Exception x) when (x is IOException or FormatException)
        {
            MessageBox.Show($"Fichiers de l'éditeur incomplets (dossier « donnees ») : {x.Message}", "YokaiWatch3Editor", MessageBoxButton.OK, MessageBoxImage.Error);
            Shutdown();
            return;
        }
        if (e.Args.Contains("--verifier-xq")) // cible CMake editeur_verifier_xq
        {
            MessageBox.Show(Rom.Ouvrir(Reglages.Actuels.DossierJeu) ?? XqRom.Verifier(), "Aller-retour des scripts .xq");
            Shutdown();
            return;
        }
        new MainWindow().Show();
    }
}
