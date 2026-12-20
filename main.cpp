#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include <isautils.h>          // SAUtils

// ================== MOD INFO ==================
MYMODCFG(net.CrizjR.Smartped, AIPedController, 1.0, CrizjR)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2)
    ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.4)   // SAUtils
END_DEPLIST()

// ================== GLOBAL ==================
ISAUtils* sautils = nullptr;

bool g_ShowMenu = false;

// Simpan handle 3 NPC terdekat
int g_NearestPeds[3] = { -1, -1, -1 };
int g_NearestCount = 0;

// ================== FUNCTION ==================
void ClearNearestPeds()
{
    for (int i = 0; i < 3; i++) g_NearestPeds[i] = -1;
    g_NearestCount = 0;
}

// Cari 3 NPC terdekat dari player
void FindNearestPeds(float maxDistance = 15.0f)
{
    ClearNearestPeds();

    if (!sautils) return;

    // Ambil posisi player
    float px, py, pz;
    sautils->ScriptCommand(&scm_00A0, 0, &px, &py, &pz); // GET_CHAR_COORDINATES player

    // Catatan:
    // Cara paling stabil di mobile saat ini masih menggunakan opcode pencarian ped.
    // Kita pakai pendekatan sederhana dulu (bisa dikembangkan pakai ped pool nanti).

    // Contoh pendekatan sementara (pseudo - nanti diganti yang lebih akurat):
    // Loop beberapa kali dengan radius berbeda atau gunakan opcode yang tersedia.

    // Untuk versi 1, kita siapkan tempatnya dulu.
    // Nanti kita isi dengan cara yang lebih reliable.
}

// ================== COMMANDS ==================

// 1. Fight - NPC menyerang player
void Command_Fight()
{
    if (g_NearestCount == 0) return;

    for (int i = 0; i < g_NearestCount; i++)
    {
        int ped = g_NearestPeds[i];
        if (ped == -1) continue;

        // TASK_KILL_CHAR_ON_FOOT (contoh)
        // sautils->ScriptCommand(&scm_01C9 atau opcode yang sesuai, ped, player);
        // Catatan: opcode harus disesuaikan dengan yang tersedia di SAUtils
    }
}

// 2. Talk
void Command_Talk()
{
    // Beri animasi / task bicara
}

// 3. Give Money ke NPC
void Command_GiveMoney()
{
    // Kurangi uang player + efek ke NPC
}

// 4. Recruit / Follow
void Command_Recruit()
{
    // Buat NPC mengikuti player
    // Bisa pakai TASK_FOLLOW_FOOTSTEPS atau group
}

// 5. Give Money to Player (NPC kasih uang ke kita)
void Command_GiveMoneyToPlayer()
{
    // Tambah uang player + animasi
}

// ================== MENU HANDLER ==================
void OnMenuSelect(int choice)
{
    FindNearestPeds(15.0f); // Cari ulang sebelum perintah

    switch (choice)
    {
        case 1: Command_Fight(); break;
        case 2: Command_Talk(); break;
        case 3: Command_GiveMoney(); break;
        case 4: Command_Recruit(); break;
        case 5: Command_GiveMoneyToPlayer(); break;
        case 0: g_ShowMenu = false; break; // Close
    }
}

// ================== MOD LOAD ==================
extern "C" void OnModLoad()
{
    logger->SetTag("AIPedController");
    logger->Info("AIPedController v1.0 loaded");

    sautils = (ISAUtils*)GetInterface("SAUtils");
    if (!sautils)
    {
        logger->Error("SAUtils tidak ditemukan! Pastikan libSAUtils.so terpasang.");
        return;
    }

    logger->Info("SAUtils berhasil dimuat");
}
