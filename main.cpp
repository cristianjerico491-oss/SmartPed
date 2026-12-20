#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

// SAUtils
#include <isautils.h>
ISAUtils* sautils = nullptr;

// ================== CONFIG ==================
MYMODCFG(net.CrizjR.Smartped, AIPedController, 1.0, CrizjR)

// ================== GLOBAL ==================
bool g_bShowMenu = false;
bool g_bButtonPressed = false;

// Posisi tombol LAUNCH (bisa diubah)
float g_ButtonX = 50.0f;
float g_ButtonY = 200.0f;
float g_ButtonW = 140.0f;
float g_ButtonH = 45.0f;

// ================== FORWARD ==================
void DrawLaunchButton();
void DrawMenu();
void FindNearestPeds(int maxCount);
void CommandFight();
void CommandTalk();
void CommandGiveMoney();
void CommandRecruit();
void CommandGiveMoneyToPlayer();

// ================== MOD LOAD ==================
extern "C" void OnModLoad()
{
    logger->Info("AIPedController loaded");

    // Ambil interface SAUtils
    sautils = (ISAUtils*)GetInterface("SAUtils");
    if (!sautils)
    {
        logger->Error("SAUtils not found! Please install libSAUtils.so");
        return;
    }

    logger->Info("SAUtils found");
}

// ================== MAIN LOOP ==================
// Hook ke tempat yang sering dipanggil setiap frame (contoh)
// Kamu bisa ganti dengan hook yang lebih tepat nanti (Render, Idle, dll)

void ProcessPlugin()
{
    // Gambar tombol
    DrawLaunchButton();

    // Gambar menu kalau aktif
    if (g_bShowMenu)
    {
        DrawMenu();
    }
}

// ================== DRAW BUTTON ==================
void DrawLaunchButton()
{
    // TODO: Gunakan CFont / CSprite2d untuk menggambar tombol
    // Contoh pseudo:
    // CFont::SetScale(...);
    // CFont::SetColor(...);
    // CFont::PrintString(g_ButtonX, g_ButtonY, "LAUNCH");

    // Deteksi sentuhan (perlu implementasi touch)
    // Jika tombol ditekan:
    // g_bShowMenu = !g_bShowMenu;
}

// ================== DRAW MENU ==================
void DrawMenu()
{
    // Menu sederhana berisi:
    // 1. Fight
    // 2. Talk
    // 3. Give Money
    // 4. Recruit / Follow
    // 5. Give Money to Me
    // 6. Close

    // Nanti diisi dengan drawing + touch detection
}

// ================== PED FINDER ==================
void FindNearestPeds(int maxCount = 3)
{
    // Pseudo logic:
    // 1. Ambil posisi player
    // 2. Loop ped pool
    // 3. Hitung jarak
    // 4. Ambil 3 terdekat yang valid (bukan player, hidup, dll)
}

// ================== COMMANDS ==================
void CommandFight()
{
    // Buat 3 NPC terdekat menyerang player
    // Bisa pakai opcode / task:
    // TASK_KILL_CHAR_ON_FOOT atau sejenisnya
}

void CommandTalk()
{
    // Beri task bicara (animasi default)
}

void CommandGiveMoney()
{
    // Kurangi uang player, kasih ke NPC (atau cuma visual)
}

void CommandRecruit()
{
    // Buat NPC follow player
    // Bisa pakai TASK_FOLLOW_FOOTSTEPS atau group
}

void CommandGiveMoneyToPlayer()
{
    // Simulasi NPC kasih uang ke player
}

// ================== CONTOH HOOK (nanti dilengkapi) ==================
/*
DECL_HOOKv(IdleHook)
{
    IdleHook();
    ProcessPlugin();
}
*/
