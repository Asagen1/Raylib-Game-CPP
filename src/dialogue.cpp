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
        case Voice::Warden: return {196, 206, 216, 255};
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
                {"CONTROL", Voice::Vale, "JUST SO WE'RE ON THE SAME PAGE, YOU DIDN'T TIE OFF YOUR BOAT. HIGH TIDE IS IN FORTY MINUTES."},
                {"CONTROL", Voice::Vale, "OKAY, STRONG SILENT TYPE. COOL. WORKS FOR ME. HEAD EAST ALONG THE SEAWALL. THERE'S AN AUTOMATED PILLBOX AT FIFTY METERS, AND ITS TARGETING SOFTWARE HASN'T HAD A PATCH SINCE BEFORE YOU QUIT."},
                {"ROOK", Voice::Rook, "WHO'S THIS?"},
                {"CONTROL", Voice::Vale, "CALL ME CONTROL. AND BEFORE YOU ASK, NO, I'M NOT SENDING AN EXTRACTION BOAT. MOSTLY BECAUSE YOU JUST GROUNDED YOURS ON A REEF. KEEP MOVING, ROOK."},
                {"THE WARDEN", Voice::Warden, "GOOD EVENING. YOU ARE... EARLY. FACILITY HOURS ARE CLOSED TO UNAUTHORIZED PERSONNEL. PLEASE RETURN TO YOUR... CELL. THANK YOU FOR YOUR COOPERATION."},
                {"CONTROL", Voice::Vale, "IGNORE THE PA. MANAGEMENT'S BEEN ON AUTOPILOT FOR A YEAR."},
                {"CONTROL", Voice::Vale, "WATCH THE TARGETING LASERS. EVERYTHING OUT HERE RUNS ON A ONE-SECOND DELAY. IF YOU STAY IN ONE SPOT, YOU'RE DEAD. IF YOU KEEP WALKING, THEY'RE JUST SHOOTING AT YOUR GHOST."},
                {"CONTROL", Voice::Vale, "SEE THE SANDBAGS ALONG THE WALL? THEY'RE STACKED ON THE OCEAN SIDE. NOBODY HERE WAS LOOKING AT THE SEA, ROOK. KEEP CLIMBING TOWARD BATTERY 4."},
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
                {"THE WARDEN", Voice::Warden, "THE CATHEDRAL HAS BEEN WAITING FOR YOUR VOICE."},
                {"ROOK", Voice::Rook, "I CAME TO TURN THE FLEET OFF."},
                {"THE WARDEN", Voice::Warden, "THEN LISTEN TO IT FIRST. EVERY SPEAKER IN THIS NAVE REMEMBERS SOMEONE."},
                {"VALE", Voice::Vale, "THE WARDEN IS IN THERE, ROOK. THE CHOIR IS ITS BODY."},
            };
        case 6:
            return {
                {"KESSLER", Voice::Kessler, "YOU ARE LATE, PILOT. THE CAGE IS HOLDING. BARELY."},
                {"ROOK", Voice::Rook, "YOU PUT MY SQUAD IN MACHINES."},
                {"KESSLER", Voice::Kessler, "I PUT THEM ON DUTY. THERE IS A DIFFERENCE. THE CORE IS WAKING."},
                {"VALE", Voice::Vale, "DO NOT LISTEN TO HIM. HE IS AFRAID."},
            };
        case 7:
            return {
                {"VALE", Voice::Vale, "THE SEA HAS PULLED BACK. THE FLATS ARE OPEN."},
                {"ROOK", Voice::Rook, "WHAT IS DOWN THERE?"},
                {"CORE", Voice::Core, "ROOK. COME HOME."},
                {"ROOK", Voice::Rook, "NO."},
            };
        default:
            return {};
    }
}

std::vector<DialogueLine> BossIntroLines(int act, int slot)
{
    if (act == 1) {
        switch (slot) {
            case 0:
                return {
                    {"THE WARDEN", Voice::Warden, "PERIMETER BREACH AT... BATTERY FOUR. ISSUING STANDARD DETERRENT. HAVE A PLEASANT... EVENING."},
                    {"CONTROL", Voice::Vale, "THAT'S OLD MULE. TWIN COASTAL CANNONS, AUTOMATED LOADERS. STAY OUT OF ITS LINE OF SIGHT AND KEEP MOVING - IT AIMS WHERE YOU WERE, NOT WHERE YOU ARE."},
                    {"CONTROL", Voice::Vale, "HEADS UP, THE LOADER ARMS ARE ADAPTING. IT'S FIRING A SECOND SHELL TO LEAD YOUR PATH NOW. BAIT THE FIRST SHOT, THEN CUT BACK."},
                };
            case 1:
                return {
                    {"CONTROL", Voice::Vale, "...DON'T READ TOO MUCH INTO THE STONEWORK. THE MAINTENANCE BOTS DON'T GET OUT MUCH."},
                    {"ROOK", Voice::Rook, "YOUR NAME'S ON THE WALL."},
                    {"CONTROL", Voice::Vale, "CLERICAL ERROR. HAPPENS ALL THE TIME. KEEP MOVING."},
                    {"THE WARDEN", Voice::Warden, "RECORD DISCREPANCY RESOLVED. UPDATING... PERSONNEL STATUS. PLEASE HOLD STILL FOR... ENGRAVING."},
                    {"CONTROL", Voice::Vale, "WATCH THE CRANE ARM! IF IT DROPS A SLAB, USE IT FOR COVER - JUST DON'T STAND NEXT TO IT WHEN THE CHISEL COMES DOWN."},
                    {"CONTROL", Voice::Vale, "SHOCKWAVE'S DELAYED BY A SECOND! JUMP AFTER THE IMPACT, NOT DURING!"},
                };
            case 2:
                return {
                    {"THE WARDEN", Voice::Warden, "ATTENTION: ACOUSTIC ANOMALIES DETECTED IN SECTOR FOUR. REMIND STAFF NOT TO... WHISTLE... NEAR THE RELAY LINES."},
                    {"CONTROL", Voice::Vale, "ACOUSTIC MINES. THEY RECORD WHATEVER NOISE YOU MAKE AND DETONATE ON THE REPLAY. WALK SOFT, OR BAIT THEM AND RUN."},
                    {"CONTROL", Voice::Vale, "SEE HOW THE DISHES ABOVE THE TREES ARE ANGLED? EVERY SINGLE ONE POINTS INWARD. IT'S NOT JUST TRACKING YOU ANYMORE, ROOK. IT'S PRACTICING."},
                    {"ECHO HOUND", Voice::Warden, "...POINTED INLAND."},
                    {"CONTROL", Voice::Vale, "UGH. I HATE THESE THINGS. RECON DRONE WITH A TAPE DECK. SHOOT IT BEFORE IT FINISHES BUFFERING!"},
                    {"CONTROL", Voice::Vale, "STOP SPRAYING! IT'S RECORDING YOUR GUNFIRE AND BLASTING THE EXACT SAME BURST BACK AT YOU A SECOND LATER! SINGLE SHOTS, THEN SIDESTEP!"},
                };
            case 3:
                return {
                    {"THE WARDEN", Voice::Warden, "YOU HAVE REACHED... STATION HUSH. PLEASE KEEP YOUR VOICE DOWN. THE BASEMENT IS... RECORDING."},
                    {"CONTROL", Voice::Vale, "THAT ARRAY IS WIRED STRAIGHT INTO THE DEEP LATTICE. IF IT FINISHES MAPPING YOUR ACOUSTIC PROFILE, EVERY GUN ON THIS ISLAND WILL KNOW YOUR FOOTSTEPS BEFORE YOU TAKE THEM. SHOOT THE DISH COUPLINGS!"},
                    {"CONTROL", Voice::Vale, "IT'S REPLAYING YOUR LAST TEN SECONDS! DON'T CROSS YOUR OWN PATH OR YOU'LL WALK STRAIGHT INTO YOUR OWN BULLETS!"},
                };
        }
    }
    return {};
}

std::vector<DialogueLine> BossOutroLines(int act, int slot)
{
    if (act == 1) {
        switch (slot) {
            case 0:
                return {
                    {"ROOK", Voice::Rook, "BARRELS ARE WELDED DOWN. POINTED INLAND."},
                    {"CONTROL", Voice::Vale, "YEAH. EVERYTHING ON THIS ROCK IS. MERIDIAN DIDN'T BUILD A FORT, ROOK - THEY BUILT A LID. PATH TO THE TERRACE IS THROUGH THE MAINTENANCE GATE ON YOUR LEFT."},
                };
            case 1:
                return {
                    {"ROOK", Voice::Rook, "FRIENDLY PLACE."},
                    {"CONTROL", Voice::Vale, "WAIT UNTIL YOU SEE THE GIFT SHOP. JUNGLE TRAIL'S JUST PAST THE ARCHWAY. WATCH YOUR STEP - THE SENSORS GET WEIRD UNDER THE RADAR LINE."},
                };
            case 2:
                return {
                    {"UNKNOWN VOICE", Voice::Ilya, "-LISTEN TO ME. LEFT OF THE BROKEN LIGHT. ALWAYS LEFT. DON'T FOLLOW THE-"},
                    {"ROOK", Voice::Rook, "CONTROL."},
                    {"CONTROL", Voice::Vale, "CORRUPTED BUFFER. JUST JUNK DATA FROM THE OLD TEST RUNS. DON'T WORRY ABOUT IT, ROOK - TAKE THE LADDER AT THE END OF THE TUNNEL. YOU'RE RIGHT BELOW STATION HUSH."},
                };
        }
    }
    return {};
}

std::vector<DialogueLine> BossPhaseLines(int act, int slot, int phase)
{
    if (act == 1 && slot == 3) {
        if (phase == 2) {
            return {
                {"THE LISTENER", Voice::Core, "MARA... VOSS. DAX... CALDER. ILYA... SATO. IONA... VALE."},
                {"CONTROL", Voice::Vale, "STAY OFF THE CATWALK EDGES WHEN THAT CENTRAL BELL DROPS!"},
            };
        }
        if (phase == 3) {
            return {
                {"CONTROL", Voice::Vale, "WAIT - THE HYDRAULICS ARE UNLOCKING! THE WHOLE HEADLAND IS TURNING!"},
                {"CONTROL", Voice::Vale, "IT'S RE-ORIENTING! THOSE DISHES HAVEN'T FACED OUTWARD IN SIX YEARS - WATCH THE RESONANCE BEAMS!"},
                {"CONTROL", Voice::Vale, "ONE DISH LEFT! PUT IT DOWN!"},
            };
        }
    }
    return {};
}

std::vector<DialogueLine> CheckpointLines(int, int)
{
    return {};
}

std::vector<DialogueLine> ActOutroLines(int act)
{
    switch (act) {
        case 1:
            return {
                {"THE CORE", Voice::Core, "...YOU'RE EARLY. THE SEA GIVES BACK WHAT IT TOOK."},
                {"CONTROL", Voice::Vale, "DON'T LISTEN TO THAT! CUT YOUR EXTERNAL MIC - NOW!"},
                {"SKUA", Voice::Mara, "SKUA INBOUND. WATCH THE CANOPY."},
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
        case 5:
            return {
                {"THE WARDEN", Voice::Warden, "THE CHOIR IS QUIET. I CAN HEAR THE MAMMOTH BELOW."},
                {"VALE", Voice::Vale, "THE NEXT WAVE IS REMEMBER. IT WILL USE EVERYTHING WE LOVED AGAINST US."},
                {"ROOK", Voice::Rook, "THEN WE REMEMBER THEM FIRST."},
            };
        case 6:
            return {
                {"KESSLER", Voice::Kessler, "YOU WERE ALWAYS THE CRACK."},
                {"ROOK", Voice::Rook, "THE CAGE IS OPEN, KESSLER."},
                {"KESSLER", Voice::Kessler, "THEN THE SEA WILL COME IN."},
                {"WARDEN", Voice::Warden, "THE ECHOES ARE SURFACING. THEY WANT TO GO."},
                {"ROOK", Voice::Rook, "THEN LET THEM GO."},
                {"VALE", Voice::Vale, "IT IS NOT OVER. SOMETHING IS STILL RISING."},
            };
        default:
            return {};
    }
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
    dialogueWrapped = WrapText(dialogueLines[dialogueIndex].text, 47);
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
    int startBoss = pendingBossIndex;
    int nextAct = pendingAct;
    pendingBossIndex = -1;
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

    if (next == Scene::Results) {
        if (skipStory) {
            if (nextAct > 0) BeginAct(nextAct);
            else {
                scene = Scene::Menu;
                menuIndex = 0;
                timer = 0;
                audio.StartMusic(BgmMenu);
            }
            return;
        }
        resultsAct = actIndex;
        resultsNextAct = nextAct;
        scene = Scene::Results;
        clearTimer = 0;
        return;
    }

    scene = next;
    if (next == Scene::Play) {
        if (startBoss >= 0) StartBossFight(startBoss);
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
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 76});

    // Gunmetal, amber and steel dialogue frame. No purple fills or trim.
    const float bx = 16, by = 146, bw = 448, bh = 112;
    DrawRectangle((int)bx + 2, (int)by + 3, (int)bw, (int)bh, {0, 0, 0, 120});
    DrawRectangle((int)bx, (int)by, (int)bw, (int)bh, {14, 18, 24, 240});
    DrawRectangle((int)bx + 1, (int)by + 1, (int)bw - 2, 1, {88, 100, 114, 255});
    DrawRectangle((int)bx + 1, (int)by + 2, (int)bw - 2, 1, {34, 42, 50, 255});
    DrawRectangle((int)bx, (int)by + (int)bh - 3, (int)bw, 3, {34, 42, 50, 255});
    DrawRectangle((int)bx, (int)by, (int)bw, 2, {242, 193, 78, 255});
    DrawRectangle((int)bx, (int)by + (int)bh - 2, (int)bw, 2, {242, 193, 78, 255});
    DrawRectangle((int)bx, (int)by, 2, (int)bh, {242, 193, 78, 255});
    DrawRectangle((int)bx + (int)bw - 2, (int)by, 2, (int)bh, {242, 193, 78, 255});

    if (dialogueIndex < 0 || dialogueIndex >= (int)dialogueLines.size()) return;
    const DialogueLine& line = dialogueLines[dialogueIndex];

    // Portrait bay on the left: 127px wide, 24px from the screen edge.
    // Crisp 127x127 sprites draw 1:1; the older 96x103 placeholders are
    // centered at native size so they are never stretched or clipped.
    Texture2D portrait = art.portrait[(int)line.voice];
    if (portrait.id != 0) {
        int px = 24 + (127 - portrait.width) / 2;
        int py = 248 - portrait.height;
        DrawTexture(portrait, px, py, WHITE);
    }

    // Steel divider between the portrait bay and the text column.
    DrawRectangle(154, (int)by + 10, 2, (int)bh - 20, {58, 70, 82, 255});
    DrawRectangle(154, (int)by + 10, 1, (int)bh - 20, {112, 124, 138, 255});

    const float tx = 162;
    Color accent = SpeakerColor(line.voice);
    DrawRectangle((int)tx, (int)by + 9, 3, 9, accent);
    Text(art, line.speaker, tx + 8, by + 10, 1, accent);
    DrawRectangle((int)tx, (int)by + 25, (int)(bx + bw - tx - 12), 1, {82, 94, 108, 255});
    DrawRectangle((int)tx, (int)by + 26, (int)(bx + bw - tx - 12), 1, {30, 38, 46, 255});

    int shown = (int)dialogueChars;
    float ty = by + 34;
    for (const std::string& wrapped : dialogueWrapped) {
        int n = std::clamp(shown, 0, (int)wrapped.size());
        if (n > 0) {
            std::string part = wrapped.substr(0, n);
            Text(art, part.c_str(), tx, ty, 1, {240, 234, 220, 255});
        }
        shown -= (int)wrapped.size();
        ty += 13;
    }

    if (dialogueChars >= dialogueLength && fmodf(timer, 0.9f) < 0.55f) {
        float px = bx + bw - 18;
        float py = by + bh - 15;
        DrawTriangle({px, py - 4}, {px, py + 4}, {px + 6, py}, {242, 193, 78, 255});
    }
}
