#include <gf/gf_thread.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_crypto_aes.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <if/if_snap_save.h>
#include <nt/nt_etc_file.h>
#include <nt/nt_etc_watching.h>
#include <nt/nt_net_report.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_upload_eval.h>
#include <nt/nt_offline.h>
#include <ip/ip_switch.h>
#include <mt/mt_prng.h>
#include <revolution/DWC/dwc_nastime.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <types.h>

nteWatching::nteWatching(Heaps::HeapType heap) : gfThread(this, 0xF, 0x2000, Heaps::Thread) {
    m_unk348 = 0;
    m_unk34C = 0;
    m_unk358 = 0;
    m_unk350 = 0x64;
    m_sbs = new (heap) nteSBS(1);
    m_sbs->unk50 = this;
    m_sbs->unk4C = this;
    m_heap = heap;
    m_unk398 = 0;
    m_unk38C = 0;
    m_unk390 = 0;
    m_crypto = NULL;
}

nteWatching::~nteWatching() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (!terminated) {
        m_unk398 = 1;
        OSResumeThread(&m_thread);
        bool running;
        while (running = OSIsThreadTerminated(&m_thread) == true, !running) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    if (m_crypto != NULL) {
        delete m_crypto;
        m_crypto = NULL;
    }
    netReport("SBS\x82\xCC\x89\xF0\x95\xFA\n");
    m_sbs->exit();
}

// HYPOTHESIS: m_unk34C is the result (1 running, 0 done, 2 net error, 3 SBS error), m_unk350 the request
// (0 upload, 1 download, 0x64 none), m_unk388/m_unk390 the error flags with m_unk38C the error code, m_unk398 the
// abort request and m_unk384 the countdown in seconds; the strings name the steps.
void nteWatching::run() {
    m_unk34C = 1;
    if (m_unk398) {
        return;
    }
    m_unk388 = 0;
    m_unk390 = 0;
    s64 start = OSGetTime();

    DWCAccUserData* userData = ntFriendInfo::getInstance()->getUserData();
    if (!ntFriendInfo::getInstance()->isValid(userData)) {
        ntFriendInfo::getInstance()->resetData();
        userData = ntFriendInfo::getInstance()->getUserData();
    }

    netReport("\x1b[31m [startupSBS] \x1b[00m\n");
    if (!m_sbs->startupSBS(userData, "smashbrosxwii", "3AxIg4", 44)) {
        netReport("!!!startupSBS Failed \n");
        goto setResult;
    }

    netReport("\x1b[31m [startupSBS-Wait] \x1b[00m\n");
    while (!m_sbs->_fInitialized) {
        if (m_unk398) {
            goto finishSBS;
        }
        if (!isInTime(start)) {
            m_unk38C = 10204;
            m_unk390 = 1;
            goto finishSBS;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }

    if (m_unk350 == 0) {
        s32 winCount[50];
        netReport("\x1b[31m [Upload] \x1b[00m\n");
        if (m_crypto == NULL) {
            netReport("アップするデータが生成できないため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        if (!m_sbs->downloadWinCount(winCount)) {
            netReport("!!!downloadWinCount Failed \n");
            goto finishSBS;
        }
        netReport("SBS Upload-1\n");
        while (m_sbs->isBusy()) {
            if (m_unk398) {
                goto finishSBS;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                goto finishSBS;
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
        netReport("SBS Upload-2\n");
        if (m_sbs->unk58 != 0) {
            netReport("各キャラ勝利数の取得に失敗したため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        netReport("SBS Upload-3\n");
        if (!_judgeUpload(winCount)) {
            netReport("評価が低いため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        netReport("SBS Upload-4\n");

        s32 kinds[4];
        int count = 0;
        int winner = 0;
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        for (int i = 0; i < 7; i++) {
            if (result->m_playersResultInfo[i].m_state <= 1) {
                kinds[count] = result->m_playersResultInfo[i].m_characterKind;
                if (result->m_playersResultInfo[i].m_rank == 0) {
                    winner = count;
                }
                count++;
            }
        }
        m_sbs->updateBattleInfo(winner, kinds[0], kinds[1], kinds[2], kinds[3], count);

        netReport("SBS Upload-5\n");
        if (m_sbs->upload(0, m_crypto->m_dst, m_crypto->m_dstSize)) {
            netReport("SBS Upload-6\n");
            while (m_sbs->isBusy()) {
                if (m_unk398) {
                    goto finishSBS;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    goto finishSBS;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            netReport("SBS Upload-7\n");
            if (m_sbs->unk58 == 0) {
                m_unk34C = 0;
            }
        }
    } else if (m_unk350 == 1) {
        netReport("\x1b[31m [Download] \x1b[00m\n");
        bool stored = false;
        u8 tries = 0;
        void* buffer = NULL;
        while (!stored && tries <= 2) {
            DWCDate date;
            DWCTime time;
            OSCalendarTime calendar;

            buffer = gfHeapManager::alloc(m_heap, 0x4B400, 32);
            if (buffer == NULL) {
                netReport("バッファが確保できませんでした\n");
                break;
            }
            if (!m_sbs->download(buffer, 0x4B400, &date, &time)) {
                break;
            }
            while (m_sbs->isBusy()) {
                if (m_unk398) {
                    break;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    break;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            if (m_unk398) {
                break;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                break;
            }
            if (m_sbs->unk58 != 0) {
                break;
            }

            gfCryptoAES crypto;
            crypto.m_freeDst = true;
            if (!crypto.decrypt(buffer, 0x4B400, m_heap)) {
                break;
            }
            while (!crypto.m_isDone) {
                if (m_unk398) {
                    break;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    break;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            if (m_unk398) {
                break;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                break;
            }
            if (crypto.m_result != 0) {
                break;
            }

            gfHeapManager::free(buffer);
            buffer = NULL;

            OSTicksToCalendarTime(m_sbs->cnvTime(&date, &time), &calendar);
            netReport("配信時間： %04d年%02d月%02d日 %02d:%02d:%02d\n", calendar.year, calendar.month + 1, calendar.mday,
                      calendar.hour, calendar.min, calendar.sec);
            OSTicksToCalendarTime(m_sbs->getTime(), &calendar);
            netReport("現在時間： %04d年%02d月%02d日 %02d:%02d:%02d\n", calendar.year, calendar.month + 1, calendar.mday,
                      calendar.hour, calendar.min, calendar.sec);

            s64 delivered = m_sbs->cnvTime(&date, &time);
            s64 diff = m_sbs->getTime() - delivered;
            u16 countdown = 0;
            u16 elapsed = diff / OS_TIME_SPEED;
            if (elapsed <= 30) {
                countdown = 45 - elapsed;
            } else if (elapsed <= 60) {
                countdown = 75 - elapsed;
            }
            if (countdown >= 15 && countdown <= 45) {
                if (_storeData(crypto.m_dst)) {
                    m_unk384 = countdown;
                    stored = true;
                    m_unk34C = 0;
                    netReport("カウントダウン %d 秒\n", countdown);
                } else {
                    m_unk38C = 10203;
                    m_unk390 = 1;
                    break;
                }
            }
            tries++;
            if (!stored) {
                netReport("ちなみに失敗したカウントダウン時間 [%d]\n", countdown);
            }
        }
        if (!stored && !m_unk390) {
            m_unk38C = 10205;
            m_unk390 = 1;
        }
        if (buffer != NULL) {
            gfHeapManager::free(buffer);
        }
    }

finishSBS:
    netReport("\x1b[31m [finishSBS] \x1b[00m\n");
    if (m_sbs->isBusy()) {
        m_sbs->cancel();
        while (m_sbs->isBusy()) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    if (!m_sbs->finishSBS()) {
        OSReport("Fail finishSBS\n");
    }
    while (m_sbs->isBusy()) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }

setResult:
    if (m_unk388 == 1 && m_unk34C == 1) {
        m_unk34C = 2;
    }
    if (m_unk390 == 1 && m_unk34C == 1) {
        m_unk34C = 3;
    }
    if (m_unk34C == 1) {
        if (m_unk350 == 1) {
            m_unk38C = 10203;
            m_unk34C = 3;
        } else {
            m_unk34C = 0;
        }
    }
    m_unk348 = 1;
    netReport("\x1b[31m [Termnated] \x1b[00m\n");
}

bool nteWatching::cancel() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (terminated) {
        return false;
    }
    if (m_unk350 == 0x64) {
        return false;
    }
    m_sbs->cancel();
    m_unk398 = 1;
    netReport("\x1b[31m [cancel] \x1b[00m\n");
    return true;
}

bool nteWatching::upload() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (terminated) {
        return false;
    }
    if (m_unk350 != 0x64) {
        return false;
    }
    netReport("nteWatching::upload()\n");
    if (m_crypto == NULL) {
        void* buffer = NULL;
        u32 size = 0;
        if (_makeDataForUL(&buffer, &size)) {
            m_crypto = new (m_heap) gfCryptoAES();
            netReport("nteWatching::upload() create gfCryptoAES %p\n", m_crypto);
            if (m_crypto != NULL) {
                m_crypto->m_freeDst = true;
                if (m_crypto->encrypt(buffer, size, m_heap)) {
                    netReport("nteWatching::upload() start encrypt pBuffer(%p), dwSizeFileData=%d, _nHeapType=%d\n",
                              buffer, size, m_heap);
                    while (!m_crypto->m_isDone) {
                        OSSleepTicks(OS_MSEC_TO_TICKS(1));
                    }
                }
                netReport("nteWatching::upload() end encrypt\n");
                if (m_crypto->m_result != 0) {
                    netReport("nteWatching::upload() end encrypt faild!!!\n");
                    delete m_crypto;
                    m_crypto = NULL;
                }
                if (buffer != NULL) {
                    gfHeapManager::free(buffer);
                }
            }
        }
    }
    m_unk350 = 0;
    OSResumeThread(&m_thread);
    return true;
}

bool nteWatching::download() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (terminated) {
        return false;
    }
    if (m_unk350 != 0x64) {
        return false;
    }
    m_unk350 = 1;
    OSResumeThread(&m_thread);
    return true;
}

void nteWatching::showError(s32 kind, s32 code) {
    netReport("\x1b[31m nteWatching : Error = %d \x1b[00m\n");
    if (code == 6) {
        m_unk398 = 1;
    } else if (code == 7) {
        m_unk398 = 1;
    }
    if (kind != 0) {
        m_unk388 = 1;
    }
}

void nteWatching::notifySBSEndProc(s32 arg, s32 code) {
    s32 err = m_sbs->getErrorCode(code);
    if (err != 0) {
        m_unk38C = err;
        m_unk390 = 1;
        m_unk398 = 1;
    }
}

// Packs the recorded replay into a one-section file for the upload; the caller frees the buffer.
bool nteWatching::_makeDataForUL(void** data, u32* size) {
    void* replay = NULL;
    u32 replaySize = 0;
    if (ipSwitch::getInstance()->m_keyRecorder->m_overflow) {
        netReport("KeyRecordバッファがオーバーフローしている\n");
        return false;
    }

    ipSwitch::getInstance()->m_keyRecorder->getBufferData(&replay, &replaySize);
    ipKeyRecorder::clearOnamae(static_cast<ipReplayHeader*>(replay));
    // The limit is in minutes, with six seconds to spare.
    u16 maxFrames = nteGlobal::getUploadSizeLimit() * 3600 + 360;
    if (ipSwitch::getInstance()->m_keyRecorder->m_buffer->frames > maxFrames) {
        netReport("Uploadしていい限界を超えている\n");
        return false;
    }

    nteFileDataReplay fileData(Heaps::MenuInstance);
    fileData.setData(replay, replaySize);
    nteSection section;
    section.createSection(&fileData, OSGetTime(), Heaps::MenuInstance, 0, NULL);
    nteFile file(Heaps::MenuInstance);
    if (!file.addSection(section.getData())) {
        netReport("ファイルの生成に失敗\n");
        return false;
    }
    u32 fileSize = file.getDataFileSize();
    void* buffer = gfHeapManager::alloc(Heaps::MenuInstance, fileSize, 32);
    if (buffer == NULL) {
        netReport("メモリがたんねぇ\n");
        return false;
    }
    file.makeFile(static_cast<u8*>(buffer));
    *size = fileSize;
    *data = buffer;
    return true;
}

// Hands the replay of a downloaded file to the recorder and keeps the settings of its match.
bool nteWatching::_storeData(void* data) {
    u8 sections = nteFile::getSections_Direct(static_cast<u8*>(data));
    if (sections != 1) {
        netReport("大観戦のデータは１セクションで構成されているはずです sections=[%d]\n", sections);
        return false;
    }

    nteSection section;
    if (!section.setSection(nteFile::getSectionData_Direct(static_cast<u8*>(data), 0))) {
        netReport("\x1b[31mファイルのVersion,またはCRCが一致しません\x1b[00m\n");
        return false;
    }
    nteFileDataReplay* replay = static_cast<nteFileDataReplay*>(section.extractData(m_heap));
    if (replay == NULL) {
        netReport("ファイルが変です\n");
        return false;
    }

    bool result = false;
    int type = replay->m_type;
    if (type != 2) {
        netReport("このデータは[%d]です。　　リプレイじゃない!!\n", type);
    } else {
        // The payload follows a 0x34-byte header.
        ipReplayHeader* header = reinterpret_cast<ipReplayHeader*>(replay->m_data + 0x34);
        u32 size = replay->m_size;
        ipSwitch* input = ipSwitch::getInstance();
        if (input->m_keyRecorder->setBufferData(header, size)) {
            result = true;
        } else {
            netReport("ipSwitchにデータをセットできませんでした\n");
        }
        if (result == true) {
            gmGlobalModeMelee* info = &header->baseInfo;
            m_unk35C = info->m_meleeInitData.m_gameMode;
            m_unk35D = info->m_meleeInitData.m_numPlayers;
            m_unk35E = info->m_meleeInitData.m_stageKind;
            m_unk386 = info->m_meleeInitData.m_isTeams;
            for (u8 i = 0; i < 7; i++) {
                m_unk360[i] = info->m_playersInitData[i].m_characterKind;
                m_unk367[i] = info->m_playersInitData[i].m_colorNo;
                m_unk36E[i] = info->m_playersInitData[i].m_teamNo;
                m_unk375[i] = info->m_playersInitData[i].m_state;
                m_unk37C[i] = info->m_playersInitData[i].m_playerId;
            }
            m_unk384 = 0;
        }
    }
    delete replay;
    return result;
}

static inline u64 readMask(const u8* p) {
    return ((u64)p[0] << 56) + ((u64)p[1] << 48) + ((u64)p[2] << 40) + ((u64)p[3] << 32) + ((u64)p[4] << 24) +
           ((u64)p[5] << 16) + ((u64)p[6] << 8) + (u64)p[7];
}

// Decides at random, from the server settings and the finished match, whether to upload it (map name
// nteWatching::_judgeUpload); winCount holds the server's win count of each character kind.
bool nteWatching::_judgeUpload(s32* winCount) {
    nteGlobal::setTryUpload(nteGlobal::getTryUpload() + 1);
    const nteUploadSetting* setting = reinterpret_cast<const nteUploadSetting*>(nteGlobal::getUploadSetting());

    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int players = 0;
    int humans = 0;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state == 0) {
            players++;
            humans++;
        } else if (result->m_playersResultInfo[i].m_state == 1) {
            players++;
        }
    }

    if (setting->m_rates.m_uploadRepeatedly == 0 && nteGlobal::getULCount() != 0) {
        return false;
    }

    if (setting->m_rates.m_checkCharaStage == 0) {
        netReport("Uploadしてはいけないキャラを無視します\n");
    } else {
        u64 stageMask = readMask(setting->m_stageMask);
        u16 stage = result->m_stageKind;
        u32 bit = 1 << (stage - 32);
        if (stage < 32) {
            bit = 1 << stage;
        }
        if (stage < 32) {
            netReport("32 より小さいステージです\n");
            if (!(reinterpret_cast<u32*>(&stageMask)[1] & bit)) {
                netReport("Uploadしてはいけないステージでした\n");
                return false;
            }
        } else {
            netReport("32 より大きいステージです\n");
            if (!(reinterpret_cast<u32*>(&stageMask)[0] & bit)) {
                netReport("Uploadしてはいけないステージでした\n");
                return false;
            }
        }
        netReport("Uploadして良いステージです\n");

        u64 charaMask = readMask(setting->m_charaMask);
        for (int i = 0; i < 7; i++) {
            if (result->m_playersResultInfo[i].m_state <= 1) {
                if (!(charaMask & (1ULL << result->m_playersResultInfo[i].m_characterKind))) {
                    netReport("Uploadしてはいけないキャラが含まれている mask %012llu cKind %d\n", charaMask,
                              result->m_playersResultInfo[i].m_characterKind);
                    return false;
                }
            }
        }
    }

    int rate = setting->m_rates.m_serverLoadRate;
    if (rate <= randi(99)) {
        netReport("サーバ負荷対策に引っかかりました\n");
        return false;
    }

    switch (_getOverlapCnt(result)) {
    case 2:
        rate = setting->m_rates.m_overlapRate[0];
        break;
    case 3:
        rate = setting->m_rates.m_overlapRate[1];
        break;
    case 4:
        rate = setting->m_rates.m_overlapRate[2];
        break;
    default:
        rate = 100;
        break;
    }
    if (rate <= randi(99)) {
        netReport("キャラかぶり対策に引っかかりました\n");
        return false;
    }

    if (result->m_isTeams == 1) {
        rate = setting->m_rates.m_teamRate;
        if (rate <= randi(99)) {
            netReport("チームバトル対策に引っかかりました\n");
            return false;
        }
    }

    rate = 0;
    switch (players) {
    case 4:
        switch (humans) {
        case 4:
            rate = setting->m_rates.m_players4Rate[0];
            break;
        case 3:
            rate = setting->m_rates.m_players4Rate[1];
            break;
        case 2:
            rate = setting->m_rates.m_players4Rate[2];
            break;
        case 1:
            rate = setting->m_rates.m_players4Rate[3];
            break;
        }
        break;
    case 3:
        switch (humans) {
        case 3:
            rate = setting->m_rates.m_players3Rate[0];
            break;
        case 2:
            rate = setting->m_rates.m_players3Rate[1];
            break;
        case 1:
            rate = setting->m_rates.m_players3Rate[2];
            break;
        }
        break;
    case 2:
        switch (humans) {
        case 2:
            rate = setting->m_rates.m_players2Rate[0];
            break;
        case 1:
            rate = setting->m_rates.m_players2Rate[1];
            break;
        }
        break;
    }
    if (rate <= randi(99)) {
        netReport("プレーヤー対策に引っかかりました\n");
        netReport("プレーヤ数　%d/%d　　UL確率 %d%%\n", humans, players, rate);
        return false;
    }

    u32 total = 0;
    for (int i = 0; i < 46; i++) {
        total += winCount[i];
    }
    int average = total / 35;

    int winner = 0x3E;
    gmResultInfo* winResult = g_GameGlobal->m_resultInfo;
    for (int i = 0; i < 7; i++) {
        if (winResult->m_playersResultInfo[i].m_state <= 1 && winResult->m_playersResultInfo[i].m_rank == 0) {
            winner = winResult->m_playersResultInfo[i].m_characterKind;
            break;
        }
    }
    if (winner == 0x3E) {
        netReport("勝利キャラがわかりませんでした\n");
        return false;
    }

    // Characters with several forms count the wins of all of them.
    int wins = winCount[winner];
    switch (winner) {
    case 3:
    case 4:
        wins = winCount[3] + winCount[4];
        break;
    case 12:
    case 44:
        wins = winCount[12] + winCount[44];
        break;
    case 14:
    case 15:
        wins = winCount[14] + winCount[15];
        break;
    case 17:
    case 18:
        netReport("何で？(ポポとナナが勝利者として登録されている)\n");
    case 16:
        wins = winCount[17] + winCount[18] + winCount[16];
        break;
    case 23:
    case 45:
        wins = winCount[23] + winCount[45];
        break;
    case 29:
    case 31:
    case 33:
        wins = winCount[29] + winCount[31] + winCount[33];
        break;
    }

    int ratio = 0;
    if (average != 0) {
        ratio = wins * 100 / average;
    }
    int correct;
    if (ratio <= 20) {
        correct = setting->m_rates.m_winCorrect[10];
    } else if (ratio <= 40) {
        correct = setting->m_rates.m_winCorrect[9];
    } else if (ratio <= 60) {
        correct = setting->m_rates.m_winCorrect[8];
    } else if (ratio <= 80) {
        correct = setting->m_rates.m_winCorrect[7];
    } else if (ratio <= 100) {
        correct = setting->m_rates.m_winCorrect[6];
    } else if (ratio <= 120) {
        correct = setting->m_rates.m_winCorrect[5];
    } else if (ratio <= 140) {
        correct = setting->m_rates.m_winCorrect[4];
    } else if (ratio <= 160) {
        correct = setting->m_rates.m_winCorrect[3];
    } else if (ratio <= 180) {
        correct = setting->m_rates.m_winCorrect[2];
    } else if (ratio <= 200) {
        correct = setting->m_rates.m_winCorrect[1];
    } else {
        correct = setting->m_rates.m_winCorrect[0];
    }
    netReport("平均値%dに対する勝利回数の補正値(nCorrectValue)が %dでした\n", ratio, correct);

    int hitRate = 0;
    int hits[7];
    for (int i = 0; i < 7; i++) {
        hits[i] = result->m_playersResultInfo[i].m_unk22C;
    }
    int hitSum = 0;
    int hitHumans = 0;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state == 0) {
            hitSum += hits[i];
            hitHumans++;
        }
    }
    int hitAverage = 0;
    if (hitHumans != 0) {
        hitAverage = hitSum / hitHumans;
    }
    if (hitAverage >= setting->m_rates.m_hitThreshold[0]) {
        hitRate = correct + 100;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[1]) {
        hitRate = correct + 75;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[2]) {
        hitRate = correct + 50;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[3]) {
        hitRate = correct + 25;
    }
    netReport("Human合計はじき回数 %d / Human %d = 平均はじき回数 %d\n", hitSum, hitHumans, hitAverage);
    if (setting->m_rates.m_hitThreshold[0] == 0) {
        netReport("激しく動いている試合の評価を無視します\n");
    } else if (hitRate <= randi(99)) {
        netReport("激しく動いている試合判定で引っかかりました UL率 %d%%\n", hitRate);
        return false;
    }
    if (hitRate > 100) {
        hitRate = 100;
    }
    ipKeyRecorder* recorder = ipSwitch::getInstance()->m_keyRecorder;
    recorder->m_buffer->m_uploadJudgeRate = hitRate;

    int eval = nteUpdateEvaluator::getInstance()->getUnk4();
    eval += nteUpdateEvaluator::getInstance()->getUnkC();
    if (players == 2) {
        netReport("対戦プレイヤー数が2\n");
        int sum2 = 0;
        int humans2 = 0;
        for (int i = 0; i < 7; i++) {
            if (result->m_playersResultInfo[i].m_state == 0) {
                sum2 += hits[i];
                humans2++;
            }
        }
        int average2 = 0;
        if (humans2 != 0) {
            average2 = sum2 / humans2;
        }
        if (average2 >= setting->m_rates.m_hitThreshold[0]) {
            eval += setting->m_rates.m_twoPlayerBonus[0];
        } else if (average2 >= setting->m_rates.m_hitThreshold[1]) {
            eval += setting->m_rates.m_twoPlayerBonus[1];
        } else if (average2 >= setting->m_rates.m_hitThreshold[2]) {
            eval += setting->m_rates.m_twoPlayerBonus[2];
        } else if (average2 >= setting->m_rates.m_hitThreshold[3]) {
            eval += setting->m_rates.m_twoPlayerBonus[3];
        }
    }

    bool noDamage = false;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state <= 1 && result->m_playersResultInfo[i].m_takeDamage == 0) {
            noDamage = true;
            break;
        }
    }
    if (noDamage) {
        eval -= setting->m_rates.m_noDamagePenalty;
    }

    nteUpdateEvaluator::getInstance()->DamagePostProcess();
    eval -= nteUpdateEvaluator::getInstance()->getUnk10();
    eval += correct;
    if (eval <= randi(99)) {
        netReport("良い試合展開ではなかった\n");
        netReport("UL確率 %d%%\n", eval);
        return false;
    }
    if (eval > 100) {
        eval = 100;
    }
    recorder = ipSwitch::getInstance()->m_keyRecorder;
    recorder->m_buffer->m_uploadRate = eval;
    netReport("良い試合展開でした %d\n", eval);
    nteGlobal::addULCount();
    nteGlobal::setUploaded(nteGlobal::getUploaded() + 1);
    return true;
}

// How many players (humans and computers) use the most used character.
int nteWatching::_getOverlapCnt(gmResultInfo* result) {
    struct Count {
        int m_characterKind;
        int m_count;
    } counts[7];
    int i;
    int j;
    for (i = 0; i < 7; i++) {
        counts[i].m_characterKind = -1;
        counts[i].m_count = 0;
    }
    for (i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state <= 1) {
            int kind = result->m_playersResultInfo[i].m_characterKind;
            for (j = 0; j < 7; j++) {
                if (counts[j].m_characterKind < 0) {
                    counts[j].m_characterKind = kind;
                    counts[j].m_count = 1;
                    break;
                } else if (kind == counts[j].m_characterKind) {
                    counts[j].m_count++;
                    break;
                }
            }
        }
    }
    // BUG: the maximum takes the entry the last player was counted in (j), not entry i.
    int most = 0;
    for (i = 0; i < 7; i++) {
        if (counts[i].m_characterKind >= 0 && most < counts[i].m_count) {
            most = counts[j].m_count;
        }
    }
    return most;
}
