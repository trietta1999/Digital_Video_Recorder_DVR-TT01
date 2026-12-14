#include "ui.h"
#include "CommonData.h"
#include "CommonLibrary.h"
#include "ScreenMapping.h"
#include "MainScreen.h"
#include "VideoInfoScreen.h"
#include "VideoRecordListScreen.h"
#include "SettingScreen.h"

static lv_timer_t* timerGetSystemData = nullptr; /// Timer for periodic system data updates (Clock, Storage)
static int currentExtIndex = 0;                  /// Currently selected external storage device index
static lv_obj_t* dummyVolumeUpKey = nullptr;     /// Virtual key for volume up control
static lv_obj_t* dummyVolumeDownKey = nullptr;   /// Virtual key for volume down control
static lv_obj_t* dummyPlayPauseKey = nullptr;    /// Virtual key for play/pause toggle

static void CreateDateTimeStr(std::string& dateStr, std::string& timeStr)
{
    // Format system date and time strings based on user settings
    char buffDate[MAX_PATH] = { 0 };
    char buffTime[MAX_PATH] = { 0 };
    char separator = 0;
    auto systime = common_lib::GetSystemDateTime();

    // Determine the date separator character
    switch (setting_data::DateSeparator.GetValue())
    {
    case (short)dropdownlist_lib::DD_DATE_SEPARATOR_e::Period:
        separator = '.';
        break;
    case (short)dropdownlist_lib::DD_DATE_SEPARATOR_e::Slash:
        separator = '/';
        break;
    case (short)dropdownlist_lib::DD_DATE_SEPARATOR_e::Dash:
        separator = '-';
        break;
    case (short)dropdownlist_lib::DD_DATE_SEPARATOR_e::Space:
        separator = ' ';
        break;
    default:
        break;
    }

    // Determine the date format order
    switch (setting_data::DateFormat.GetValue())
    {
    case (short)dropdownlist_lib::DD_DATE_FORMAT_e::DDMMYYYY:
        sprintf(buffDate, "%02d%c%02d%c%04d", systime.wDay, separator, systime.wMonth, separator, systime.wYear);
        break;
    case (short)dropdownlist_lib::DD_DATE_FORMAT_e::MMDDYYYY:
        sprintf(buffDate, "%02d%c%02d%c%04d", systime.wMonth, separator, systime.wDay, separator, systime.wYear);
        break;
    case (short)dropdownlist_lib::DD_DATE_FORMAT_e::YYYYMMDD:
        sprintf(buffDate, "%04d%c%02d%c%02d", systime.wYear, separator, systime.wMonth, separator, systime.wDay);
        break;
    default:
        break;
    }

    sprintf(buffTime, "%02d:%02d:%02d", systime.wHour, systime.wMinute, systime.wSecond);

    dateStr = buffDate;
    timeStr = buffTime;
}

MainScreen::MainScreen(SCREEN_NAME screen) : BaseScreen(screen)
{
    CREATE_OBJECT(dummyVolumeUpKey);
    CREATE_OBJECT(dummyVolumeDownKey);
    CREATE_OBJECT(dummyPlayPauseKey);

    // Configure button interactions
    ListButtonCallback = {
        { ui_btnNewVideo       , OnClickNew            , LV_EVENT_CLICKED       },
        { ui_btnNewVideo       , OnClickNew            , LV_EVENT_SHORT_CLICKED },
        { ui_btnCloseVideo     , OnClickClose          , LV_EVENT_CLICKED       },
        { ui_btnCloseVideo     , OnClickClose          , LV_EVENT_SHORT_CLICKED },
        { ui_btnVideoRecordList, OnClickVideoRecordList, LV_EVENT_CLICKED       },
        { ui_btnVideoRecordList, OnClickVideoRecordList, LV_EVENT_SHORT_CLICKED },
        { ui_btnSystemSetting  , OnClickSystemSetting  , LV_EVENT_CLICKED       },
        { ui_btnSystemSetting  , OnClickSystemSetting  , LV_EVENT_SHORT_CLICKED },
        { ui_btnRec            , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnPlay           , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnPause          , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnStop           , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnSound          , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnSound          , OnClickOperator       , LV_EVENT_SHORT_CLICKED },
        { ui_btnFastForward    , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnFastRewind     , OnClickOperator       , LV_EVENT_CLICKED       },
        { ui_btnFastForward    , OnClickOperator       , LV_EVENT_SHORT_CLICKED },
        { ui_btnFastRewind     , OnClickOperator       , LV_EVENT_SHORT_CLICKED },
        { ui_btnStorageUSB     , OnClickStorageUSB     , LV_EVENT_CLICKED       },
        { dummyVolumeUpKey     , OnClickVolume         , LV_EVENT_SHORT_CLICKED },
        { dummyVolumeDownKey   , OnClickVolume         , LV_EVENT_SHORT_CLICKED },
        { dummyPlayPauseKey    , OnClickOperator       , LV_EVENT_SHORT_CLICKED },
    };

    // Configure data observers for UI syncing
    ListDataUpdateCallback = {
        { []() { return system_data::DeviceChange.GetState();    }, UpdateExtDevice },
        { []() { return system_data::CurrentDate.GetState();     }, UpdateDate      },
        { []() { return system_data::CurrentTime.GetState();     }, UpdateTime      },
        { []() { return system_data::FreeStorage.GetState();     }, UpdateStorage   },
        { []() { return system_data::FreeUSBStorage.GetState();  }, UpdateStorage   },
        { []() { return system_data::CurrentState.GetState();    }, UpdateButton    },
        { []() { return system_data::IsTempVideoInfo.GetState(); }, UpdateButton    },
    };

    // Mapping physical keys to UI buttons
    ListButtonVkCode = {
        { ui_btnSound          , VK_VOLUME_MUTE },
        { ui_btnFastForward    , VK_RIGHT       },
        { ui_btnRLFastRewind   , VK_LEFT        },
        { ui_btnNewVideo       , VK_F1          },
        { ui_btnCloseVideo     , VK_F2          },
        { ui_btnVideoRecordList, VK_F3          },
        { ui_btnVideoRecordList, VK_APPS        },
        { ui_btnSystemSetting  , VK_F4          },
        { dummyVolumeUpKey     , VK_VOLUME_UP   },
        { dummyVolumeDownKey   , VK_VOLUME_DOWN },
    };

    lv_obj_update_layout(ui_wndReview); // Forcing component recalculation after screen changes

    // Load temporary video metadata if available
    if (!system_data::IsTempVideoInfo.GetValue())
    {
        // Get temp video info
        auto info = videoinfo_lib::GetTempData();

        // Data is available
        if (!info.IsAllNone())
        {
            videoinfo_lib::CreateCurrentInfoFromInfo(info);

            input_data::VideoEvent.SetValue(info.videoEvent);
            input_data::VideoName.SetValue(info.videoName);
            input_data::VideoCategory.SetValue(info.videoCategory);
            input_data::VideoDesc.SetValue(info.videoDesc);
            input_data::VideoAuthor.SetValue(info.videoAuthor);

            // Init temp video info
            system_data::IsTempVideoInfo.SetValue(true);
        }
    }

    // Init state
    system_data::CurrentState.SetValue(STATE_TYPE::S_STOP);

    // Initialize video review window if enabled in settings
    if (setting_data::PreviewVideoState.GetValue())
    {
        // Show review sub-screen
        videorecord_lib::StartExternalWindow(ui_wndReview, REVIEW_SCREENNAME, "");
    }

    UpdateSoundButton();

    // Start the system update timer
    timerGetSystemData = lv_timer_create([](lv_timer_t* timer) {
        std::string buffDate = "", buffTime = "";

        CreateDateTimeStr(buffDate, buffTime);

        // Sync system data to shared state
        system_data::CurrentDate.SetValue(buffDate);
        system_data::CurrentTime.SetValue(buffTime);
        system_data::FreeStorage.SetValue(storage_lib::GetDriveFreeStorage(common_lib::ConvertWStringToString(common_lib::GetSystemPath())));

        const auto& listExtDrive = storage_lib::GetExternalDrivesList();

        if (listExtDrive.size())
        {
            if (currentExtIndex >= listExtDrive.size())
            {
                currentExtIndex = 0;
            }

            system_data::FreeUSBStorage.SetValue(storage_lib::GetDriveFreeStorage(listExtDrive[currentExtIndex].letter));
        }

        // Check live stream mode is ON or not
        if (common_lib::IsLiveStreamModeOn())
        {
            lv_obj_add_state(ui_btnRec, LV_STATE_CHECKED);
        }
        else
        {
            lv_obj_remove_state(ui_btnRec, LV_STATE_CHECKED);
        }
        }, TIMECYCLE_1SEC, nullptr);
}

MainScreen::~MainScreen()
{
    lv_timer_del(timerGetSystemData); // Cleanup timer
    timerGetSystemData = nullptr;

    // Exit review sub-screen
    videorecord_lib::StopExternalWindow(); // Close video window
}

void MainScreen::OnClickNew(lv_event_t* event)
{
    ScreenMapping::GetInstance().ChangeScreen(SCREEN_NAME::SCREEN_VIDEO_INPUT); // Navigate to metadata input
    VideoInfoScreen::VideoInfoScreenInit();
}

void MainScreen::OnClickClose(lv_event_t* event)
{
    // Reset all temporary recording data
    // Clear input data
    input_data::VideoEvent.SetValue("");
    input_data::VideoName.SetValue("");
    input_data::VideoCategory.SetValue("");
    input_data::VideoDesc.SetValue("");
    input_data::VideoAuthor.SetValue("");

    // Clear temp video info
    videoinfo_lib::ClearTempData();

    // Clear current video info
    videoinfo_lib::videoinfo_t info;
    videoinfo_lib::CreateCurrentInfoFromInfo(info);

    system_data::IsTempVideoInfo.SetValue(false);

    // Stop playback/record
    // Call button event Stop
    event->current_target = ui_btnStop;
    OnClickOperator(event);
}

void MainScreen::OnClickOperator(lv_event_t* event)
{
    auto obj = (lv_obj_t*)(event->current_target);
    auto state = system_data::CurrentState.GetValue();

    if (obj == ui_btnRec)
    {
        videoinfo_lib::UpdateCurrentInfoDateTime(); // Capture start time

        // Prepare video metadata for the new record
        // Create current video info
        videoinfo_lib::videoinfo_t info = {
            current_videoinfo_data::VideoID.GetValue(),
            current_videoinfo_data::VideoEvent.GetValue(),
            current_videoinfo_data::VideoName.GetValue(),
            current_videoinfo_data::VideoCategory.GetValue(),
            current_videoinfo_data::VideoDesc.GetValue(),
            current_videoinfo_data::VideoAuthor.GetValue(),
            {
                current_videoinfo_data::VideoYear.GetValue(),
                current_videoinfo_data::VideoMonth.GetValue(),
                0,
                current_videoinfo_data::VideoDay.GetValue(),
                current_videoinfo_data::VideoHour.GetValue(),
                current_videoinfo_data::VideoMinute.GetValue(),
                current_videoinfo_data::VideoSecond.GetValue(),
                0
            }
        };

        // Add new video info to data
        videoinfo_lib::CreateNewData(info.videoID, info);

        // Show record sub-screen
        videorecord_lib::StartExternalWindow(ui_wndReview, RECORD_SCREENNAME, current_videoinfo_data::VideoID.GetValue());

        system_data::CurrentState.SetValue(STATE_TYPE::S_RECORD);
    }
    else if (obj == ui_btnPlay)
    {
        if (state == STATE_TYPE::S_STOP)
        {
            // Show play sub-screen
            videorecord_lib::StartExternalWindow(ui_wndReview, PLAY_SCREENNAME, current_videoinfo_data::VideoID.GetValue());
        }
        else if (state == STATE_TYPE::S_PAUSE)
        {
            // Send unpause
            videorecord_lib::ExecutePause();
        }

        system_data::CurrentState.SetValue(STATE_TYPE::S_PLAY);
    }
    else if (obj == ui_btnPause)
    {
        // Send pause
        videorecord_lib::ExecutePause();

        system_data::CurrentState.SetValue(STATE_TYPE::S_PAUSE);
    }
    else if (obj == dummyPlayPauseKey)
    {
        if ((state == STATE_TYPE::S_STOP)
            || (state == STATE_TYPE::S_PAUSE)
            )
        {
            if ((lv_obj_get_state(ui_btnPlay) & LV_STATE_DISABLED) != LV_STATE_DISABLED)
            {
                event->current_target = ui_btnPlay;
                OnClickOperator(event);
            }
        }
        else if (state == STATE_TYPE::S_PLAY)
        {
            if ((lv_obj_get_state(ui_btnPause) & LV_STATE_DISABLED) != LV_STATE_DISABLED)
            {
                event->current_target = ui_btnPause;
                OnClickOperator(event);
            }
        }
    }
    else if (obj == ui_btnStop)
    {
        if ((state == STATE_TYPE::S_RECORD)
            || (state == STATE_TYPE::S_PLAY)
            || (state == STATE_TYPE::S_PAUSE)
            )
        {
            if (state == STATE_TYPE::S_RECORD)
            {
                if (setting_data::PlayVideoState.GetValue())
                {
                    // Show play sub-screen
                    videorecord_lib::StartExternalWindow(ui_wndReview, PLAY_SCREENNAME, current_videoinfo_data::VideoID.GetValue());

                    system_data::CurrentState.SetValue(STATE_TYPE::S_PLAY);
                }
                else if (setting_data::PreviewVideoState.GetValue())
                {
                    // Show review sub-screen
                    videorecord_lib::StartExternalWindow(ui_wndReview, REVIEW_SCREENNAME, "");

                    system_data::CurrentState.SetValue(STATE_TYPE::S_STOP);
                }
                else
                {
                    videorecord_lib::StopExternalWindow();

                    system_data::CurrentState.SetValue(STATE_TYPE::S_STOP);
                }
            }
            else if ((state == STATE_TYPE::S_PLAY)
                || (state == STATE_TYPE::S_PAUSE)
                )
            {
                if (setting_data::PreviewVideoState.GetValue())
                {
                    // Show review sub-screen
                    videorecord_lib::StartExternalWindow(ui_wndReview, REVIEW_SCREENNAME, "");
                }
                else
                {
                    videorecord_lib::StopExternalWindow();
                }

                system_data::CurrentState.SetValue(STATE_TYPE::S_STOP);
            }
        }
        else if (state == STATE_TYPE::S_RECORD)
        {
            if (setting_data::PlayVideoState.GetValue())
            {
                // Show play sub-screen
                videorecord_lib::StartExternalWindow(ui_wndReview, PLAY_SCREENNAME, current_videoinfo_data::VideoID.GetValue());

                system_data::CurrentState.SetValue(STATE_TYPE::S_PLAY);
            }
            else
            {
                system_data::CurrentState.SetValue(STATE_TYPE::S_STOP);
            }
        }
    }
    else if (obj == ui_btnSound)
    {
        soundvolume_lib::ToggleMute();

        UpdateSoundButton();
    }
    else if (obj == ui_btnFastRewind)
    {
        videorecord_lib::ExecuteSeek(true, false);
    }
    else if (obj == ui_btnFastForward)
    {
        videorecord_lib::ExecuteSeek(false, true);
    }
}

void MainScreen::OnClickVideoRecordList(lv_event_t* event)
{
    ScreenMapping::GetInstance().ChangeScreen(SCREEN_NAME::SCREEN_VIDEO_RECORDLIST);
}

void MainScreen::OnClickStorageUSB(lv_event_t* event)
{
    const auto& listExtDrive = storage_lib::GetExternalDrivesList();

    if (currentExtIndex < listExtDrive.size() - 1)
    {
        currentExtIndex++;
    }
    else
    {
        currentExtIndex = 0;
    }

    UpdateStorage();
}

void MainScreen::OnClickSystemSetting(lv_event_t* event)
{
    systemsetting_lib::SetupTempSetting();
    ScreenMapping::GetInstance().ChangeScreen(SCREEN_NAME::SCREEN_SETTING);
    SettingScreen::InitSettingScreen();
}

void MainScreen::OnClickVolume(lv_event_t* event)
{
    auto obj = (lv_obj_t*)(event->current_target);

    if (obj == dummyVolumeUpKey)
    {
        soundvolume_lib::ChangeVolume(true, false);
    }
    else if (obj == dummyVolumeDownKey)
    {
        soundvolume_lib::ChangeVolume(false, true);
    }

    UpdateSoundButton();
}

void MainScreen::UpdateDate()
{
    lv_label_set_text(ui_lblDate, system_data::CurrentDate.GetValue().c_str());
}

void MainScreen::UpdateTime()
{
    lv_label_set_text(ui_lblTime, system_data::CurrentTime.GetValue().c_str());
}

void MainScreen::UpdateStorage()
{
    lv_label_set_text(ui_lblStorage, system_data::FreeStorage.GetValue().c_str());
    lv_label_set_text(ui_lblStorageUSB, system_data::FreeUSBStorage.GetValue().c_str());
    lv_label_set_text_fmt(ui_lblStorageUSBIndex, "%d", currentExtIndex + 1);
}

void MainScreen::UpdateButton()
{
    auto state = system_data::CurrentState.GetValue();
    auto isTempVideoInfo = system_data::IsTempVideoInfo.GetValue();

    lv_obj_remove_state(ui_btnNewVideo, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnCloseVideo, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnRec, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnPlay, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnPause, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnStop, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnSound, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnFastForward, LV_STATE_DISABLED);
    lv_obj_remove_state(ui_btnFastRewind, LV_STATE_DISABLED);

    // Update New button
    if ((state == STATE_TYPE::S_RECORD)
        || (state == STATE_TYPE::S_PLAY)
        || (state == STATE_TYPE::S_PAUSE)
        )
    {
        lv_obj_add_state(ui_btnNewVideo, LV_STATE_DISABLED);
    }

    // Update Close button
    if (!isTempVideoInfo)
    {
        lv_obj_add_state(ui_btnCloseVideo, LV_STATE_DISABLED);
    }

    // Update Rec button
    if ((!isTempVideoInfo)
        || (state == STATE_TYPE::S_RECORD)
        || (state == STATE_TYPE::S_PLAY)
        || (state == STATE_TYPE::S_PAUSE)
        )
    {
        lv_obj_add_state(ui_btnRec, LV_STATE_DISABLED);
    }

    // Update Play button
    if (!videoinfo_lib::CheckCurrentVideoInfoPathExist()
        || (state == STATE_TYPE::S_RECORD)
        || (state == STATE_TYPE::S_PLAY)
        )
    {
        lv_obj_add_state(ui_btnPlay, LV_STATE_DISABLED);
    }

    // Update Pause button
    if ((state == STATE_TYPE::S_RECORD)
        || (state == STATE_TYPE::S_PAUSE)
        || (state == STATE_TYPE::S_STOP)
        )
    {
        lv_obj_add_state(ui_btnPause, LV_STATE_DISABLED);
    }

    // Update Stop button
    if (state == STATE_TYPE::S_STOP)
    {
        lv_obj_add_state(ui_btnStop, LV_STATE_DISABLED);
    }

    // Update Sound button
    if (state == STATE_TYPE::S_RECORD)
    {
        lv_obj_add_state(ui_btnSound, LV_STATE_DISABLED);
    }

    // Update Seek button
    if (state != STATE_TYPE::S_PLAY)
    {
        lv_obj_add_state(ui_btnFastForward, LV_STATE_DISABLED);
        lv_obj_add_state(ui_btnFastRewind, LV_STATE_DISABLED);
    }
}

void MainScreen::UpdateExtDevice()
{
    const auto& listExtDrive = storage_lib::GetExternalDrivesList();

    if (listExtDrive.size())
    {
        lv_obj_remove_flag(ui_conStorageUSB, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_obj_add_flag(ui_conStorageUSB, LV_OBJ_FLAG_HIDDEN);
    }

    ::SendMessage(system_data::WindowHandle.GetValue(), WM_DEVICECHANGE_DONE, 0, 0);
}

void MainScreen::UpdateSoundButton()
{
    if (soundvolume_lib::isMute)
    {
        lv_obj_add_state(ui_btnSound, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_remove_state(ui_btnSound, LV_STATE_CHECKED);
    }
}
