#ifndef YW3MODLOADER_GAMELOG_H
#define YW3MODLOADER_GAMELOG_H

#include <atomic>
#include <filesystem>
#include <set>
#include <thread>

// Affiche en direct, sur la sortie du lanceur, le journal de la session de jeu
// (Data\Logs\session-*.log) : Engine.exe y redirige son stderr, lignes [chargeur] comprises.
//
//   GameLog log(dir / L"Data" / L"Logs");  // AVANT CreateProcessW : note les journaux existants
//   log.start();                            // après ResumeThread : lance le second thread
//   ... WaitForSingleObject(jeu) ...
//   log.stop();                             // affiche la fin du journal, puis arrête le thread
class GameLog {
public:
    explicit GameLog(std::filesystem::path logs_dir);
    ~GameLog();

    void start();
    void stop();

private:
    void run();                                  // corps du second thread
    std::filesystem::path find_new_log() const;  // le journal apparu depuis le constructeur

    std::filesystem::path dir_;
    std::set<std::filesystem::path> before_;     // journaux des sessions précédentes
    std::atomic<bool> game_closed_{false};
    std::thread thread_;
};

#endif // YW3MODLOADER_GAMELOG_H
