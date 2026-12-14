#include "game.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

static Color SpeakerColor(Voice v)
{
    switch (v) {
        case Voice::Rook: return {242, 193, 78, 255};
        case Voice::Vale: return {110, 200, 220, 255};
        case Voice::Mara: return {230, 110, 100, 255};
        case Voice::Dax: return {235, 160, 90, 255};
        case Voice::Ilya: return {150, 220, 150, 255};
        case Voice::Kessler: return {214, 204, 184, 255};
        case Voice::Warden: return {180, 150, 230, 255};
        default: return {100, 220, 210, 255};
    }
}

static std::vector<std::string> WrapText(const char* text, int maxChars)
{
    std::vector<std::string> out;
    std::string line;
    const char* p = text;
    while (*p) {
        while (*p == ' ') p++;
        if (!*p) break;
        const char* start = p;
        while (*p && *p != ' ') p++;
        std::string word(start, p);
        if (line.empty()) {
            while ((int)word.size() > maxChars) {
                out.push_back(word.substr(0, maxChars));
                word = word.substr(maxChars);
            }
            line = word;
        } else if ((int)(line.size() + 1 + word.size()) <= maxChars) {
            line += " " + word;
        } else {
            out.push_back(line);
            while ((int)word.size() > maxChars) {
                out.push_back(word.substr(0, maxChars));
                word = word.substr(maxChars);
            }
            line = word;
        }
    }
    if (!line.empty()) out.push_back(line);
    if (out.empty()) out.push_back("");
    return out;
}

std::vector<DialogueLine> ActIntroLines(int act)
{
    switch (act) {
        case 1:
            return {
                {"VALE", Voice::Vale, "ROOK. I SEE YOUR BOAT ON THE SHORE CAMERAS. YOU SHOULD NOT HAVE COME BACK."},
                {"ROOK", Voice::Rook, "THE FLEET KILLED MY SQUAD. I AM HERE TO TURN IT OFF."},
                {"VALE", Voice::Vale, "IT IS NOT A FLEET. IT IS A CAGE. EVERY RADAR DISH ON THIS ATOLL FACES INWARD."},
                {"ROOK", Voice::Rook, "THEN IT WILL NOT SEE ME COMING."},
            };
        case 2:
            return {
                {"VALE", Voice::Vale, "SKUA IS AIRBORNE. SHE IS FASTER THAN ANYTHING YOU HAVE."},
                {"MARA", Voice::Mara, "I KNOW THAT BANDANA. I KNOW THAT BOAT."},
                {"WARDEN", Voice::Warden, "PILOT ECHO UNSTABLE. RETURN TO YOUR CELL."},
                {"ROOK", Voice::Rook, "MARA. I AM NOT LEAVING YOU IN THAT THING."},
            };
        case 3:
            return {
                {"DAX", Voice::Dax, "THIS LINE STAMPS A SHELL EVERY NINE SECONDS. I SIGNED OFF ON THE PROCESS."},
                {"ROOK", Voice::Rook, "DAX?"},
                {"DAX", Voice::Dax, "HEY, ROOK. YOU ARE STANDING ON MY PRODUCTION FLOOR."},
                {"VALE", Voice::Vale, "THE TANK IS BULWARK. DAX IS INSIDE IT."},
            };
        case 4:
            return {
                {"ILYA", Voice::Ilya, "YOU TOOK YOUR TIME, ROOK."},
                {"VALE", Voice::Vale, "ILYA HAS BEEN LEAVING YOU WARNINGS IN THE LIGHTS."},
                {"ILYA", Voice::Ilya, "THE CAGE IS A DOOR. EVERY GUARDIAN YOU KILL OPENS IT A LITTLE MORE."},
                {"ROOK", Voice::Rook, "THEN I WILL OPEN IT ALL THE WAY."},
            };
        case 5:
            return {
                {"KESSLER", Voice::Kessler, "YOU ARE LATE, PILOT. THE CAGE IS HOLDING. BARELY."},
                {"ROOK", Voice::Rook, "YOU PUT MY SQUAD IN MACHINES."},
                {"KESSLER", Voice::Kessler, "I PUT THEM ON DUTY. THERE IS A DIFFERENCE. THE CORE IS WAKING."},
                {"VALE", Voice::Vale, "DO NOT LISTEN TO HIM. HE IS AFRAID."},
            };
        default:
            return {};
    }
}

std::vector<DialogueLine> ActOutroLines(int act)
{
    switch (act) {
        case 1:
            return {
                {"VALE", Voice::Vale, "THE AIRFIELD IS AHEAD. SKUA IS LIFTING OFF THE LAGOON."},
                {"MARA", Voice::Mara, "ROOK? IS THAT YOUR BOAT? YOU ALWAYS DID FLY TOO LOW."},
                {"ROOK", Voice::Rook, "MARA. HOLD ON. I AM COMING."},
                {"WARDEN", Voice::Warden, "BREACH DETECTED. RETURN TO YOUR CELL."},
            };
        case 2:
            return {
                {"MARA", Voice::Mara, "YOU ALWAYS DID FLY TOO LOW, ROOK."},
                {"VALE", Voice::Vale, "HER ECHO IS GONE. THE WRECK IS STILL BURNING."},
                {"ROOK", Voice::Rook, "SHE KNEW ME. SHE KNEW ME AND I SHOT HER DOWN."},
                {"VALE", Voice::Vale, "THAT WAS NOT HER. IT WAS WHAT MERIDIAN MADE OF HER."},
            };
        case 3:
            return {
                {"DAX", Voice::Dax, "THE MAMMOTH IS KESSLER. FOUR LOCKS. YOU ARE THE KEY."},
                {"ROOK", Voice::Rook, "I SIGNED THE TRANSFER ORDER. I DID NOT READ IT."},
                {"DAX", Voice::Dax, "NONE OF US DID. FINISH THE JOB. DO NOT LET THEM WEAR ME."},
                {"ROOK", Voice::Rook, "I AM SORRY, DAX."},
            };
        case 4:
            return {
                {"ILYA", Voice::Ilya, "BEARING ZERO NINE FIVE. THE CORE FORTRESS IS BELOW THE SEA GATE."},
                {"ROOK", Voice::Rook, "COME WITH ME."},
                {"ILYA", Voice::Ilya, "I CANNOT LEAVE MY POST. THANK YOU FOR PULLING THE TRIGGER."},
                {"VALE", Voice::Vale, "SHE IS GONE. THE GATE IS OPEN."},
            };
        default:
            return {};
    }
}

std::vector<DialogueLine> CheckpointLines(int act)
{
    if (act != 1) return {};
    return {
        {"VALE", Voice::Vale, "THE MEMORIAL STONES BY THE WATER. FIVE NAMES. FOUR ARE YOUR SQUAD."},
        {"ROOK", Voice::Rook, "AND THE FIFTH?"},
        {"VALE", Voice::Vale, "YOURS. LISTED MISSING. THE ATOLL HAS BEEN WAITING FOR YOU."},
    };
}

std::vector<DialogueLine> VictoryLines()
{
    return {
        {"KESSLER", Voice::Kessler, "YOU WERE ALWAYS THE CRACK."},
        {"ROOK", Voice::Rook, "THE CAGE IS OPEN, KESSLER."},
        {"KESSLER", Voice::Kessler, "THEN THE SEA WILL COME IN."},
        {"WARDEN", Voice::Warden, "THE ECHOES ARE SURFACING. THEY WANT TO GO."},
        {"ROOK", Voice::Rook, "THEN LET THEM GO."},
        {"VALE", Voice::Vale, "I CAN HOLD THE DOOR. GO. DO NOT LOOK BACK."},
    };
}

std::vector<DialogueLine> EpilogueLines()
{
    return {
        {"KESSLER", Voice::Kessler, "THE SEA IS NOT AN ENEMY. IT IS A MIRROR."},
        {"VALE", Voice::Vale, "IF YOU SEE ME ON THE HORIZON, DO NOT ANSWER."},
        {"CORE", Voice::Core, "ROOK. COME HOME."},
        {"ROOK", Voice::Rook, "NO."},
    };
}

void Game::PrepareDialogueLine()
{
    dialogueWrapped.clear();
    dialogueLength = 0;
    if (dialogueIndex < 0 || dialogueIndex >= (int)dialogueLines.size()) return;
    dialogueWrapped = WrapText(dialogueLines[dialogueIndex].text, 53);
    for (const std::string& line : dialogueWrapped) dialogueLength += (int)line.size();
    dialogueChars = 0;
    dialogueVoiced = 0;
}

void Game::StartDialogue(const std::vector<DialogueLine>& lines, Scene next)
{
    dialogueLines = lines;
    dialogueIndex = 0;
    dialogueNext = next;
    dialogueDelay = 0.15f;
    scene = Scene::Dialogue;
    PrepareDialogueLine();
    if (skipStory) FinishDialogue();
}

void Game::FinishDialogue()
{
    Scene next = dialogueNext;
    bool startBoss = startBossAfterDialogue;
    int nextAct = pendingAct;
    startBossAfterDialogue = false;
    pendingAct = 0;
    dialogueLines.clear();
    dialogueWrapped.clear();

    if (next == Scene::ActCard) {
        if (nextAct > 0) {
            BeginAct(nextAct);
        } else {
            scene = Scene::Menu;
            menuIndex = 0;
            timer = 0;
            audio.StartMusic(BgmMenu);
        }
        return;
    }

    scene = next;
    if (next == Scene::Play) {
        if (startBoss) StartBossFight();
    } else if (next == Scene::Clear) {
        scene = Scene::Clear;
        clearTimer = 0;
        audio.StopMusic();
        audio.PlayJingle(audio.victory, 0.9f);
    } else if (next == Scene::Menu) {
        menuIndex = 0;
        timer = 0;
        audio.StartMusic(BgmMenu);
    }
}

void Game::UpdateDialogue(float dt, Input& in)
{
    if (dialogueLines.empty()) {
        FinishDialogue();
        return;
    }

    if (dialogueDelay > 0) dialogueDelay -= dt;

    if (dialogueChars < dialogueLength) {
        dialogueChars = std::fmin((float)dialogueLength, dialogueChars + dt * 46.0f);
        int shown = (int)dialogueChars;
        auto charAt = [&](int index) -> char {
            for (const std::string& line : dialogueWrapped) {
                if (index < (int)line.size()) return line[index];
                index -= (int)line.size();
            }
            return ' ';
        };
        for (int i = dialogueVoiced; i < shown; i++) {
            char c = charAt(i);
            if (c != ' ' && (i % 2) == 0) {
                float pitch = 0.96f + (float)(i % 3) * 0.02f;
                audio.PlayVoice((int)dialogueLines[dialogueIndex].voice, pitch, 0.42f);
            }
        }
        dialogueVoiced = shown;
    }

    bool advance = in.confirmPressed || in.jumpPressed || in.shootPressed;
    if (!advance || dialogueDelay > 0) return;

    if (dialogueChars < dialogueLength) {
        dialogueChars = (float)dialogueLength;
        dialogueVoiced = dialogueLength;
        dialogueDelay = 0.1f;
        return;
    }

    audio.Play(audio.uiMove, 1.0f, 0.5f);
    dialogueIndex++;
    if (dialogueIndex >= (int)dialogueLines.size()) {
        FinishDialogue();
        return;
    }
    PrepareDialogueLine();
    dialogueDelay = 0.12f;
}

void Game::DrawDialogue()
{
    DrawWorld();
    DrawHud();
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 84});

    const float bx = 18, by = 166, bw = 444, bh = 92;
    Panel(bx, by, bw, bh);
    DrawRectangle((int)bx + 1, (int)by + 1, (int)bw - 2, (int)bh - 2, {12, 12, 22, 255});
    DrawRectangle((int)bx + 1, (int)by + 1, (int)bw - 2, 1, {70, 62, 92, 255});

    if (dialogueIndex < 0 || dialogueIndex >= (int)dialogueLines.size()) return;
    const DialogueLine& line = dialogueLines[dialogueIndex];

    Texture2D portrait = art.portrait[(int)line.voice];
    if (portrait.id != 0) DrawTexture(portrait, 16, 118, WHITE);

    Color accent = SpeakerColor(line.voice);
    Text(art, line.speaker, bx + 106, by + 10, 1, accent);
    DrawRectangle((int)bx + 106, (int)by + 24, (int)bw - 120, 1, {90, 78, 110, 255});

    int shown = (int)dialogueChars;
    float ty = by + 32;
    for (const std::string& wrapped : dialogueWrapped) {
        int n = std::clamp(shown, 0, (int)wrapped.size());
        if (n > 0) {
            std::string part = wrapped.substr(0, n);
            Text(art, part.c_str(), bx + 106, ty, 1, {236, 232, 244, 255});
        }
        shown -= (int)wrapped.size();
        ty += 13;
    }

    if (dialogueChars >= dialogueLength && fmodf(timer, 0.9f) < 0.55f) {
        float px = bx + bw - 18;
        float py = by + bh - 14;
        DrawTriangle({px, py - 4}, {px, py + 4}, {px + 6, py}, accent);
    }
}
