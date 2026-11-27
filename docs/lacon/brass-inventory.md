# Индекс статического анализа brass_gui

Автоматический лексический индекс, не список обязательных функций. Классификация находится в REQUIREMENTS.md.
Включены объявления, конфигурация и неактивный код. Все места и условия доступны в JSON рядом.

## Символы LVGL и собственных виджетов

| Символ | Места (до 6; полные данные в JSON) |
|---|---|
| `LV_ALIGN_BOTTOM_LEFT` | `lv_conf.h:1126` |
| `LV_ALIGN_BOTTOM_RIGHT` | `lv_conf.h:1115` |
| `LV_ALIGN_TOP_MID` | `src/widgets/lv_waterfall.c:139`, `src/widgets/lv_waterfall.c:325` |
| `LV_ANIM_ON` | `src/dialog_sstv.c:127` |
| `LV_ASSERT_HANDLER` | `lv_conf.h:514` |
| `LV_ASSERT_HANDLER_INCLUDE` | `lv_conf.h:513` |
| `LV_ASSERT_OBJ` | `src/widgets/lv_bandinfo.c:64`, `src/widgets/lv_bandinfo.c:73`, `src/widgets/lv_finder.c:76`, `src/widgets/lv_finder.c:89`, `src/widgets/lv_finder.c:101`, `src/widgets/lv_finder.c:113` … (44) |
| `LV_ATTRIBUTE_EXTERN_DATA` | `lv_conf.h:633` |
| `LV_ATTRIBUTE_FAST_MEM` | `lv_conf.h:626`, `src/render/draw_img_decoded.c:17` |
| `LV_ATTRIBUTE_FLUSH_READY` | `lv_conf.h:609` |
| `LV_ATTRIBUTE_LARGE_CONST` | `lv_conf.h:620` |
| `LV_ATTRIBUTE_LARGE_RAM_ARRAY` | `lv_conf.h:623` |
| `LV_ATTRIBUTE_MEM_ALIGN` | `lv_conf.h:617` |
| `LV_ATTRIBUTE_MEM_ALIGN_SIZE` | `lv_conf.h:613` |
| `LV_ATTRIBUTE_TICK_INC` | `lv_conf.h:603` |
| `LV_ATTRIBUTE_TIMER_HANDLER` | `lv_conf.h:606` |
| `LV_BANDINFO_H` | `src/widgets/lv_bandinfo.h:7`, `src/widgets/lv_bandinfo.h:8` |
| `LV_BASE_DIR_AUTO` | `lv_conf.h:746` |
| `LV_BIDI_BASE_DIR_DEF` | `lv_conf.h:746` |
| `LV_BIG_ENDIAN_SYSTEM` | `lv_conf.h:600` |
| `LV_BIN_DECODER_RAM_LOAD` | `lv_conf.h:1012` |
| `LV_BUILD_DEMOS` | `lv_conf.h:1455`, `lv_conf.h:1461` |
| `LV_BUILD_EXAMPLES` | `lv_conf.h:1452` |
| `LV_CACHE_DEF_SIZE` | `lv_conf.h:547` |
| `LV_CALENDAR_DEFAULT_DAY_NAMES` | `lv_conf.h:787`, `lv_conf.h:789` |
| `LV_CALENDAR_DEFAULT_MONTH_NAMES` | `lv_conf.h:792` |
| `LV_CALENDAR_WEEK_STARTS_MONDAY` | `lv_conf.h:785`, `lv_conf.h:786` |
| `LV_CLAMP` | `lv_drivers/indev/libinput.c:406`, `lv_drivers/indev/libinput.c:407` |
| `LV_COLOR_DEPTH` | `lv_conf.h:30` |
| `LV_COLOR_FORMAT_ARGB8888` | `src/screenshot.c:105` |
| `LV_COLOR_FORMAT_RGB888` | `src/dialog_sstv.c:197` |
| `LV_COLOR_FORMAT_XRGB8888` | `src/widgets/lv_waterfall.c:129` |
| `LV_COLOR_MIX_ROUND_OFS` | `lv_conf.h:563` |
| `LV_CONF_H` | `lv_conf.h:17`, `lv_conf.h:18` |
| `LV_CONF_INCLUDE_SIMPLE` | `lv_drivers/display/fbdev.h:17`, `lv_drivers/indev/evdev.h:17`, `lv_drivers/indev/keyboard.h:17`, `lv_drivers/indev/libinput_drv.h:17`, `lv_drivers/indev/mouse.h:17`, `lv_drivers/indev/mousewheel.h:17` … (7) |
| `LV_COORD_MAX` | `src/dialog_swrscan.c:168`, `src/dialog_swrscan.c:198`, `src/pannel.c:101`, `src/pannel.c:102`, `src/widgets/lv_bandinfo.c:171`, `src/widgets/lv_xmeter.c:226` |
| `LV_DEF_REFR_PERIOD` | `lv_conf.h:91` |
| `LV_DEMO_BENCHMARK_ALIGNED_FONTS` | `lv_conf.h:1473` |
| `LV_DEMO_EBIKE_PORTRAIT` | `lv_conf.h:1512` |
| `LV_DEMO_MUSIC_AUTO_PLAY` | `lv_conf.h:1490` |
| `LV_DEMO_MUSIC_LANDSCAPE` | `lv_conf.h:1487` |
| `LV_DEMO_MUSIC_LARGE` | `lv_conf.h:1489` |
| `LV_DEMO_MUSIC_ROUND` | `lv_conf.h:1488` |
| `LV_DEMO_MUSIC_SQUARE` | `lv_conf.h:1486` |
| `LV_DIR_LEFT` | `src/dialog_audio_settings.c:215`, `src/dialog_audio_settings.c:226`, `src/dialog_audio_settings.c:239`, `src/dialog_audio_settings.c:255`, `src/dialog_audio_settings.c:265`, `src/dialog_audio_settings.c:306` … (28) |
| `LV_DIR_VER` | `src/dialog_sstv.c:599` |
| `LV_DISPLAY_RENDER_MODE_DIRECT` | `lv_conf.h:1273` |
| `LV_DISPLAY_RENDER_MODE_PARTIAL` | `lv_conf.h:1302` |
| `LV_DPI_DEF` | `lv_conf.h:95` |
| `LV_DRAW_BUF_ALIGN` | `lv_conf.h:132` |
| `LV_DRAW_BUF_STRIDE_ALIGN` | `lv_conf.h:129` |
| `LV_DRAW_DMA2D_HAL_INCLUDE` | `lv_conf.h:398` |
| `LV_DRAW_EVE_EVE_GENERATION` | `lv_conf.h:423` |
| `LV_DRAW_EVE_WRITE_BUFFER_SIZE` | `lv_conf.h:428` |
| `LV_DRAW_LAYER_MAX_MEMORY` | `lv_conf.h:152` |
| `LV_DRAW_LAYER_SIMPLE_BUF_SIZE` | `lv_conf.h:146` |
| `LV_DRAW_MASK_RES_CHANGED` | `src/render/draw_img_decoded.c:74`, `src/render/draw_img_decoded.c:82` |
| `LV_DRAW_MASK_RES_FULL_COVER` | `src/render/blend.c:41`, `src/render/draw_img_decoded.c:82` |
| `LV_DRAW_MASK_RES_TRANSP` | `src/render/blend.c:39` |
| `LV_DRAW_OPENGLES_TEXTURE_CACHE_COUNT` | `lv_conf.h:409` |
| `LV_DRAW_SW_ASM_CUSTOM` | `lv_conf.h:223` |
| `LV_DRAW_SW_ASM_CUSTOM_INCLUDE` | `lv_conf.h:224` |
| `LV_DRAW_SW_ASM_NEON` | `lv_conf.h:221` |
| `LV_DRAW_SW_CIRCLE_CACHE_SIZE` | `lv_conf.h:218` |
| `LV_DRAW_SW_COMPLEX` | `lv_conf.h:206`, `lv_conf.h:208` |
| `LV_DRAW_SW_DRAW_UNIT_CNT` | `lv_conf.h:195` |
| `LV_DRAW_SW_I1_LUM_THRESHOLD` | `lv_conf.h:190` |
| `LV_DRAW_SW_SHADOW_CACHE_SIZE` | `lv_conf.h:212` |
| `LV_DRAW_SW_SUPPORT_A8` | `lv_conf.h:185` |
| `LV_DRAW_SW_SUPPORT_AL88` | `lv_conf.h:184` |
| `LV_DRAW_SW_SUPPORT_ARGB8888` | `lv_conf.h:181` |
| `LV_DRAW_SW_SUPPORT_ARGB8888_PREMULTIPLIED` | `lv_conf.h:182` |
| `LV_DRAW_SW_SUPPORT_I1` | `lv_conf.h:186` |
| `LV_DRAW_SW_SUPPORT_L8` | `lv_conf.h:183` |
| `LV_DRAW_SW_SUPPORT_RGB565` | `lv_conf.h:176` |
| `LV_DRAW_SW_SUPPORT_RGB565A8` | `lv_conf.h:178` |
| `LV_DRAW_SW_SUPPORT_RGB565_SWAPPED` | `lv_conf.h:177` |
| `LV_DRAW_SW_SUPPORT_RGB888` | `lv_conf.h:179` |
| `LV_DRAW_SW_SUPPORT_XRGB8888` | `lv_conf.h:180` |
| `LV_DRAW_THREAD_PRIO` | `lv_conf.h:166` |
| `LV_DRAW_THREAD_STACK_SIZE` | `lv_conf.h:157` |
| `LV_DRAW_TRANSFORM_USE_MATRIX` | `lv_conf.h:138` |
| `LV_DRIVERS_PUBLIC_HEADERS` | `lv_drivers/CMakeLists.txt:42`, `lv_drivers/CMakeLists.txt:50` |
| `LV_DROPDOWN_POS_LAST` | `src/dialog_audio_settings.c:111`, `src/dialog_settings.c:326`, `src/dialog_settings.c:394`, `src/dialog_settings.c:435` |
| `LV_DRV_CONF_H` | `lv_drv_conf.h:12`, `lv_drv_conf.h:13` |
| `LV_DRV_DELAY_INCLUDE` | `lv_drv_conf.h:20` |
| `LV_DRV_DELAY_MS` | `lv_drv_conf.h:22` |
| `LV_DRV_DELAY_US` | `lv_drv_conf.h:21` |
| `LV_DRV_DISP_CMD_DATA` | `lv_drv_conf.h:32` |
| `LV_DRV_DISP_INCLUDE` | `lv_drv_conf.h:31` |
| `LV_DRV_DISP_PAR_CS` | `lv_drv_conf.h:45` |
| `LV_DRV_DISP_PAR_FAST` | `lv_drv_conf.h:47` |
| `LV_DRV_DISP_PAR_SLOW` | `lv_drv_conf.h:46` |
| `LV_DRV_DISP_PAR_WR_ARRAY` | `lv_drv_conf.h:49` |
| `LV_DRV_DISP_PAR_WR_WORD` | `lv_drv_conf.h:48` |
| `LV_DRV_DISP_RST` | `lv_drv_conf.h:33` |
| `LV_DRV_DISP_SPI_CS` | `lv_drv_conf.h:38` |
| `LV_DRV_DISP_SPI_WR_ARRAY` | `lv_drv_conf.h:40` |
| `LV_DRV_DISP_SPI_WR_BYTE` | `lv_drv_conf.h:39` |
| `LV_DRV_INDEV_I2C_READ` | `lv_drv_conf.h:75` |
| `LV_DRV_INDEV_I2C_RESTART` | `lv_drv_conf.h:73` |
| `LV_DRV_INDEV_I2C_START` | `lv_drv_conf.h:71` |
| `LV_DRV_INDEV_I2C_STOP` | `lv_drv_conf.h:72` |
| `LV_DRV_INDEV_I2C_WR` | `lv_drv_conf.h:74` |
| `LV_DRV_INDEV_INCLUDE` | `lv_drv_conf.h:58` |
| `LV_DRV_INDEV_IRQ_READ` | `lv_drv_conf.h:60` |
| `LV_DRV_INDEV_RST` | `lv_drv_conf.h:59` |
| `LV_DRV_INDEV_SPI_CS` | `lv_drv_conf.h:65` |
| `LV_DRV_INDEV_SPI_XCHG_BYTE` | `lv_drv_conf.h:66` |
| `LV_DRV_NO_CONF` | `lv_drivers/display/fbdev.h:16`, `lv_drivers/indev/evdev.h:16`, `lv_drivers/indev/keyboard.h:16`, `lv_drivers/indev/libinput_drv.h:16`, `lv_drivers/indev/mouse.h:16`, `lv_drivers/indev/mousewheel.h:16` … (7) |
| `LV_ENABLE_GLOBAL_CUSTOM` | `lv_conf.h:536`, `lv_conf.h:537` |
| `LV_EVENT_CANCEL` | `src/textarea_window.c:95`, `src/textarea_window.c:133` |
| `LV_EVENT_DELETE` | `src/brass_msg.c:95`, `src/brass_msg.c:106`, `src/keyboard.c:214`, `src/python/python_lv_object.c:49`, `src/python/python_lv_object.c:257` |
| `LV_EVENT_DRAW_MAIN_END` | `src/dialog_swrscan.c:245`, `src/widgets/lv_bandinfo.c:107`, `src/widgets/lv_finder.c:238`, `src/widgets/lv_spectrum.c:281`, `src/widgets/lv_spectrum3d.c:318`, `src/widgets/lv_xmeter.c:161` |
| `LV_EVENT_DRAW_TASK_ADDED` | `src/dialog_ft8.c:1183` |
| `LV_EVENT_FOCUSED` | `src/dialog_sstv.c:189` |
| `LV_EVENT_KEY` | `src/dialog.c:168`, `src/dialog_bluetooth.c:99`, `src/dialog_bluetooth.c:175`, `src/dialog_callsign.c:54`, `src/dialog_freq.c:80`, `src/dialog_ft8.c:766` … (24) |
| `LV_EVENT_LAST` | `src/brass_msg.h:21` |
| `LV_EVENT_PRESSED` | `src/buttons.c:239`, `src/buttons.c:357`, `src/dialog_ft8.c:1180`, `src/dialog_sstv.c:188`, `src/main_screen.c:798` |
| `LV_EVENT_READY` | `src/textarea_window.c:91`, `src/textarea_window.c:132` |
| `LV_EVENT_REFRESH` | `src/queue.c:44` |
| `LV_EVENT_RELEASED` | `src/buttons.c:358` |
| `LV_EVENT_VALUE_CHANGED` | `src/dialog_audio_settings.c:154`, `src/dialog_audio_settings.c:228`, `src/dialog_audio_settings.c:240`, `src/dialog_audio_settings.c:256`, `src/dialog_audio_settings.c:266`, `src/dialog_audio_settings.c:308` … (38) |
| `LV_EXPORT_CONST_INT` | `lv_conf.h:630` |
| `LV_FFMPEG_DUMP_FORMAT` | `lv_conf.h:1083` |
| `LV_FFMPEG_PLAYER_USE_LV_FS` | `lv_conf.h:1087` |
| `LV_FILE_EXPLORER_PATH_MAX_LEN` | `lv_conf.h:1229` |
| `LV_FILE_EXPLORER_QUICK_ACCESS` | `lv_conf.h:1232` |
| `LV_FINDER_CURSORS` | `src/msgs.h:27`, `src/widgets/lv_finder.c:28`, `src/widgets/lv_finder.c:117`, `src/widgets/lv_finder.c:127`, `src/widgets/lv_finder.h:24` |
| `LV_FINDER_H` | `src/widgets/lv_finder.h:7`, `src/widgets/lv_finder.h:8` |
| `LV_FLEX_ALIGN_CENTER` | `src/dialog_sstv.c:187` |
| `LV_FLEX_ALIGN_START` | `src/dialog_sstv.c:187`, `src/dialog_sstv.c:598` |
| `LV_FLEX_FLOW_COLUMN` | `src/dialog_sstv.c:186` |
| `LV_FLEX_FLOW_ROW_WRAP` | `src/dialog_sstv.c:597` |
| `LV_FONT_CUSTOM_DECLARE` | `lv_conf.h:694` |
| `LV_FONT_DEFAULT` | `lv_conf.h:697` |
| `LV_FONT_DEJAVU_16_PERSIAN_HEBREW` | `lv_conf.h:677` |
| `LV_FONT_FMT_TXT_LARGE` | `lv_conf.h:702` |
| `LV_FONT_MANAGER_NAME_MAX_LEN` | `lv_conf.h:1240` |
| `LV_FONT_MONTSERRAT_10` | `lv_conf.h:654` |
| `LV_FONT_MONTSERRAT_12` | `lv_conf.h:655` |
| `LV_FONT_MONTSERRAT_14` | `lv_conf.h:656` |
| `LV_FONT_MONTSERRAT_16` | `lv_conf.h:657` |
| `LV_FONT_MONTSERRAT_18` | `lv_conf.h:658` |
| `LV_FONT_MONTSERRAT_20` | `lv_conf.h:659` |
| `LV_FONT_MONTSERRAT_22` | `lv_conf.h:660` |
| `LV_FONT_MONTSERRAT_24` | `lv_conf.h:661` |
| `LV_FONT_MONTSERRAT_26` | `lv_conf.h:662` |
| `LV_FONT_MONTSERRAT_28` | `lv_conf.h:663` |
| `LV_FONT_MONTSERRAT_28_COMPRESSED` | `lv_conf.h:676` |
| `LV_FONT_MONTSERRAT_30` | `lv_conf.h:664` |
| `LV_FONT_MONTSERRAT_32` | `lv_conf.h:665` |
| `LV_FONT_MONTSERRAT_34` | `lv_conf.h:666` |
| `LV_FONT_MONTSERRAT_36` | `lv_conf.h:667` |
| `LV_FONT_MONTSERRAT_38` | `lv_conf.h:668` |
| `LV_FONT_MONTSERRAT_40` | `lv_conf.h:669` |
| `LV_FONT_MONTSERRAT_42` | `lv_conf.h:670` |
| `LV_FONT_MONTSERRAT_44` | `lv_conf.h:671` |
| `LV_FONT_MONTSERRAT_46` | `lv_conf.h:672` |
| `LV_FONT_MONTSERRAT_48` | `lv_conf.h:673` |
| `LV_FONT_MONTSERRAT_8` | `lv_conf.h:653` |
| `LV_FONT_SOURCE_HAN_SANS_SC_14_CJK` | `lv_conf.h:678` |
| `LV_FONT_SOURCE_HAN_SANS_SC_16_CJK` | `lv_conf.h:679` |
| `LV_FONT_UNSCII_16` | `lv_conf.h:683` |
| `LV_FONT_UNSCII_8` | `lv_conf.h:682` |
| `LV_FREETYPE_CACHE_FT_GLYPH_CNT` | `lv_conf.h:1031` |
| `LV_FREETYPE_FONT_RENDER_MODE_BITMAP` | `src/python/python_lv.c:30` |
| `LV_FREETYPE_FONT_STYLE_NORMAL` | `src/python/python_lv.c:31` |
| `LV_FREETYPE_USE_LVGL_PORT` | `lv_conf.h:1027` |
| `LV_FS_ARDUINO_ESP_LITTLEFS_LETTER` | `lv_conf.h:959` |
| `LV_FS_ARDUINO_ESP_LITTLEFS_PATH` | `lv_conf.h:960` |
| `LV_FS_ARDUINO_SD_LETTER` | `lv_conf.h:966` |
| `LV_FS_ARDUINO_SD_PATH` | `lv_conf.h:967` |
| `LV_FS_DEFAULT_DRIVER_LETTER` | `lv_conf.h:909` |
| `LV_FS_FATFS_CACHE_SIZE` | `lv_conf.h:940` |
| `LV_FS_FATFS_LETTER` | `lv_conf.h:938` |
| `LV_FS_FATFS_PATH` | `lv_conf.h:939` |
| `LV_FS_FROGFS_LETTER` | `lv_conf.h:978` |
| `LV_FS_LITTLEFS_LETTER` | `lv_conf.h:952` |
| `LV_FS_LITTLEFS_PATH` | `lv_conf.h:953` |
| `LV_FS_MEMFS_LETTER` | `lv_conf.h:946` |
| `LV_FS_POSIX_CACHE_SIZE` | `lv_conf.h:924` |
| `LV_FS_POSIX_LETTER` | `lv_conf.h:922` |
| `LV_FS_POSIX_PATH` | `lv_conf.h:923` |
| `LV_FS_STDIO_CACHE_SIZE` | `lv_conf.h:916` |
| `LV_FS_STDIO_LETTER` | `lv_conf.h:914` |
| `LV_FS_STDIO_PATH` | `lv_conf.h:915` |
| `LV_FS_UEFI_LETTER` | `lv_conf.h:973` |
| `LV_FS_WIN32_CACHE_SIZE` | `lv_conf.h:932` |
| `LV_FS_WIN32_LETTER` | `lv_conf.h:930` |
| `LV_FS_WIN32_PATH` | `lv_conf.h:931` |
| `LV_G2D_HASH_TABLE_SIZE` | `lv_conf.h:301` |
| `LV_GIF_CACHE_DECODE_DATA` | `lv_conf.h:1005` |
| `LV_GLOBAL_CUSTOM_INCLUDE` | `lv_conf.h:539` |
| `LV_GRADIENT_MAX_STOPS` | `lv_conf.h:555`, `src/python/python_lv_grad.c:41`, `src/python/python_lv_grad.c:43`, `src/python/python_lv_grad.c:60`, `src/python/python_lv_grad.c:62` |
| `LV_GRAD_DIR_HOR` | `rootfs/usr/share/brass/python/lv_const.py:63`, `rootfs/usr/share/brass/python/style.py:87`, `rootfs/usr/share/brass/python/style.py:176` |
| `LV_GRAD_DIR_NONE` | `rootfs/usr/share/brass/python/lv_const.py:61` |
| `LV_GRAD_DIR_VERT` | `rootfs/usr/share/brass/python/lv_const.py:62` |
| `LV_GRID_ALIGN_CENTER` | `src/dialog.c:172`, `src/dialog.c:239`, `src/dialog.c:259` |
| `LV_GRID_ALIGN_START` | `src/dialog.c:172`, `src/dialog.c:239`, `src/dialog.c:259` |
| `LV_GRID_CONTENT` | `src/dialog.c:232`, `src/dialog.c:252` |
| `LV_GRID_TEMPLATE_LAST` | `src/dialog.c:32`, `src/dialog.c:48`, `src/dialog.c:147`, `src/dialog.c:233`, `src/dialog.c:253` |
| `LV_HIDING_H` | `src/widgets/lv_hiding.h:7`, `src/widgets/lv_hiding.h:8` |
| `LV_IMAGE_ALIGN_CONTAIN` | `src/dialog_sstv.c:227` |
| `LV_IMAGE_HEADER_CACHE_DEF_CNT` | `lv_conf.h:551` |
| `LV_IME_PINYIN_CAND_TEXT_NUM` | `lv_conf.h:1215` |
| `LV_IME_PINYIN_K9_CAND_TEXT_NUM` | `lv_conf.h:1220` |
| `LV_IME_PINYIN_USE_DEFAULT_DICT` | `lv_conf.h:1212` |
| `LV_IME_PINYIN_USE_K9_MODE` | `lv_conf.h:1218`, `lv_conf.h:1219` |
| `LV_IMG_CF_TRUE_COLOR` | `src/render/draw_img_decoded.c:37`, `src/render/draw_img_decoded.c:80` |
| `LV_IMG_PX_SIZE_ALPHA_BYTE` | `src/render/draw_img_decoded.c:120`, `src/render/draw_img_decoded.c:123`, `src/render/draw_img_decoded.c:130`, `src/render/draw_img_decoded.c:133` |
| `LV_IMG_ZOOM_NONE` | `src/render/draw_img_decoded.c:81` |
| `LV_INDEV_STATE_PR` | `lv_drivers/indev/evdev.c:164`, `lv_drivers/indev/evdev.c:171`, `lv_drivers/indev/evdev.c:211`, `lv_drivers/indev/libinput.c:397`, `lv_drivers/indev/libinput.c:412`, `lv_drivers/indev/libinput.c:470` |
| `LV_INDEV_STATE_PRESSED` | `src/encoder.c:38`, `src/keyboard.c:94`, `src/rotary.c:43` |
| `LV_INDEV_STATE_REL` | `lv_drivers/indev/evdev.c:102`, `lv_drivers/indev/evdev.c:162`, `lv_drivers/indev/evdev.c:169`, `lv_drivers/indev/evdev.c:211`, `lv_drivers/indev/libinput.c:156`, `lv_drivers/indev/libinput.c:400` … (8) |
| `LV_INDEV_STATE_RELEASED` | `src/encoder.c:38`, `src/keyboard.c:94`, `src/keyboard.c:172` |
| `LV_INDEV_TYPE_ENCODER` | `src/encoder.c:58` |
| `LV_INDEV_TYPE_KEYPAD` | `lv_drivers/indev/evdev.c:172`, `lv_drivers/indev/evdev.c:220`, `lv_drivers/indev/libinput.c:236`, `src/keyboard.c:210`, `src/keypad.c:178`, `src/rotary.c:69` |
| `LV_INDEV_TYPE_POINTER` | `lv_drivers/indev/evdev.c:226`, `lv_drivers/indev/libinput.c:233` |
| `LV_INTTYPES_INCLUDE` | `lv_conf.h:66` |
| `LV_KEYBOARD_MODE_TEXT_UPPER` | `src/textarea_window.c:130` |
| `LV_KEY_BACKSPACE` | `lv_drivers/indev/evdev.c:178`, `lv_drivers/indev/libinput.c:437`, `lv_drivers/indev/xkb.c:163`, `src/dialog_freq.c:102`, `src/hkey.c:59` |
| `LV_KEY_DOWN` | `lv_drivers/indev/evdev.c:199`, `lv_drivers/indev/libinput.c:458`, `lv_drivers/indev/xkb.c:183`, `src/dialog_bluetooth.c:173`, `src/dialog_ft8.c:764` |
| `LV_KEY_END` | `lv_drivers/indev/xkb.c:196`, `src/keypad.c:65`, `src/textarea_window.c:47` |
| `LV_KEY_ENTER` | `lv_drivers/indev/evdev.c:181`, `lv_drivers/indev/libinput.c:440`, `lv_drivers/indev/xkb.c:167`, `src/textarea_window.c:46` |
| `LV_KEY_ESC` | `lv_drivers/indev/xkb.c:199`, `src/dialog.c:282`, `src/dialog_freq.c:106`, `src/keypad.c:52`, `src/main_screen.c:686`, `src/textarea_window.c:51` … (7) |
| `LV_KEY_HOME` | `lv_drivers/indev/xkb.c:193` |
| `LV_KEY_LEFT` | `lv_drivers/indev/evdev.c:193`, `lv_drivers/indev/libinput.c:452`, `lv_drivers/indev/xkb.c:175`, `src/main_screen.c:662` |
| `LV_KEY_NEXT` | `lv_drivers/indev/evdev.c:187`, `lv_drivers/indev/evdev.c:202`, `lv_drivers/indev/libinput.c:446`, `lv_drivers/indev/libinput.c:461`, `lv_drivers/indev/xkb.c:187` |
| `LV_KEY_PREV` | `lv_drivers/indev/evdev.c:184`, `lv_drivers/indev/libinput.c:443`, `lv_drivers/indev/xkb.c:190` |
| `LV_KEY_RIGHT` | `lv_drivers/indev/evdev.c:196`, `lv_drivers/indev/libinput.c:455`, `lv_drivers/indev/xkb.c:179`, `src/main_screen.c:674` |
| `LV_KEY_UP` | `lv_drivers/indev/evdev.c:190`, `lv_drivers/indev/libinput.c:449`, `lv_drivers/indev/xkb.c:171`, `src/dialog_ft8.c:896` |
| `LV_LABEL_LONG_TXT_HINT` | `lv_conf.h:815` |
| `LV_LABEL_TEXT_SELECTION` | `lv_conf.h:814` |
| `LV_LABEL_WAIT_CHAR_COUNT` | `lv_conf.h:816` |
| `LV_LAYOUT_GRID` | `src/dialog.c:149` |
| `LV_LGFX_USER_INCLUDE` | `lv_conf.h:1368` |
| `LV_LIBINPUT_BSD` | `lv_conf.h:1379` |
| `LV_LIBINPUT_XKB` | `lv_conf.h:1382`, `lv_conf.h:1383` |
| `LV_LIBINPUT_XKB_KEY_MAP` | `lv_conf.h:1385` |
| `LV_LIMITS_INCLUDE` | `lv_conf.h:67` |
| `LV_LINUX_FBDEV_BSD` | `lv_conf.h:1301` |
| `LV_LINUX_FBDEV_BUFFER_COUNT` | `lv_conf.h:1303` |
| `LV_LINUX_FBDEV_BUFFER_SIZE` | `lv_conf.h:1304` |
| `LV_LINUX_FBDEV_MMAP` | `lv_conf.h:1305` |
| `LV_LINUX_FBDEV_RENDER_MODE` | `lv_conf.h:1302` |
| `LV_LOG_ERROR` | `lv_drivers/indev/evdev.c:67`, `lv_drivers/indev/evdev.c:106`, `src/audio.c:210`, `src/audio.c:327`, `src/audio.c:363`, `src/audio.c:410` … (93) |
| `LV_LOG_INFO` | `lv_drivers/display/fbdev.c:99`, `lv_drivers/display/fbdev.c:145`, `lv_drivers/display/fbdev.c:160`, `src/audio.c:301`, `src/cw.c:164`, `src/dbus/bluez.c:65` … (79) |
| `LV_LOG_LEVEL` | `lv_conf.h:469` |
| `LV_LOG_LEVEL_WARN` | `lv_conf.h:469` |
| `LV_LOG_PRINTF` | `lv_conf.h:473` |
| `LV_LOG_TRACE_ANIM` | `lv_conf.h:496` |
| `LV_LOG_TRACE_CACHE` | `lv_conf.h:497` |
| `LV_LOG_TRACE_DISP_REFR` | `lv_conf.h:492` |
| `LV_LOG_TRACE_EVENT` | `lv_conf.h:493` |
| `LV_LOG_TRACE_INDEV` | `lv_conf.h:491` |
| `LV_LOG_TRACE_LAYOUT` | `lv_conf.h:495` |
| `LV_LOG_TRACE_MEM` | `lv_conf.h:489` |
| `LV_LOG_TRACE_OBJ_CREATE` | `lv_conf.h:494` |
| `LV_LOG_TRACE_TIMER` | `lv_conf.h:490` |
| `LV_LOG_USE_FILE_LINE` | `lv_conf.h:486` |
| `LV_LOG_USE_TIMESTAMP` | `lv_conf.h:482` |
| `LV_LOG_WARN` | `src/audio.c:217`, `src/audio.c:252`, `src/dbus/bluez.c:94`, `src/dbus/bluez.c:260`, `src/dbus/bluez.c:317`, `src/dbus/bluez.c:357` … (18) |
| `LV_LVGL_H_INCLUDE_SIMPLE` | `lv_drivers/display/fbdev.h:26`, `lv_drivers/indev/evdev.h:26`, `lv_drivers/indev/keyboard.h:28`, `lv_drivers/indev/libinput_drv.h:26`, `lv_drivers/indev/mouse.h:28`, `lv_drivers/indev/mousewheel.h:28` … (7) |
| `LV_MEM_ADR` | `lv_conf.h:78`, `lv_conf.h:80` |
| `LV_MEM_POOL_ALLOC` | `lv_conf.h:82` |
| `LV_MEM_POOL_EXPAND_SIZE` | `lv_conf.h:75` |
| `LV_MEM_POOL_INCLUDE` | `lv_conf.h:81` |
| `LV_MEM_SIZE` | `lv_conf.h:72` |
| `LV_NANOVG_BACKEND` | `lv_conf.h:442` |
| `LV_NANOVG_BACKEND_GLES2` | `lv_conf.h:442` |
| `LV_NANOVG_IMAGE_CACHE_CNT` | `lv_conf.h:445` |
| `LV_NANOVG_LETTER_CACHE_CNT` | `lv_conf.h:448` |
| `LV_NEMA_GFX_MAX_RESX` | `lv_conf.h:265` |
| `LV_NEMA_GFX_MAX_RESY` | `lv_conf.h:266` |
| `LV_NEMA_HAL_CUSTOM` | `lv_conf.h:250` |
| `LV_NEMA_HAL_STM32` | `lv_conf.h:251` |
| `LV_NEMA_LIB_NONE` | `lv_conf.h:245` |
| `LV_NEMA_STM32_HAL_ATTRIBUTE_POOL_MEM` | `lv_conf.h:258` |
| `LV_NEMA_STM32_HAL_INCLUDE` | `lv_conf.h:252` |
| `LV_NUTTX_DEFAULT_DRAW_BUF_USE_INDEPENDENT_IMAGE_HEAP` | `lv_conf.h:1315` |
| `LV_NUTTX_LCD_BUFFER_COUNT` | `lv_conf.h:1325` |
| `LV_NUTTX_LCD_BUFFER_SIZE` | `lv_conf.h:1326` |
| `LV_NUTTX_TOUCHSCREEN_CURSOR_SIZE` | `lv_conf.h:1333` |
| `LV_NUTTX_TRACE_FILE_PATH` | `lv_conf.h:1344` |
| `LV_OBJ_FLAG_ADV_HITTEST` | `rootfs/usr/share/brass/python/lv_const.py:29` |
| `LV_OBJ_FLAG_CHECKABLE` | `rootfs/usr/share/brass/python/lv_const.py:15` |
| `LV_OBJ_FLAG_CLICKABLE` | `rootfs/usr/share/brass/python/lv_const.py:13` |
| `LV_OBJ_FLAG_CLICK_FOCUSABLE` | `rootfs/usr/share/brass/python/lv_const.py:14` |
| `LV_OBJ_FLAG_EVENT_BUBBLE` | `rootfs/usr/share/brass/python/lv_const.py:27` |
| `LV_OBJ_FLAG_FLOATING` | `rootfs/usr/share/brass/python/lv_const.py:31` |
| `LV_OBJ_FLAG_GESTURE_BUBBLE` | `rootfs/usr/share/brass/python/lv_const.py:28` |
| `LV_OBJ_FLAG_HIDDEN` | `rootfs/usr/share/brass/python/lv_const.py:12`, `rootfs/usr/share/brass/python/top.py:26`, `rootfs/usr/share/brass/python/top.py:31`, `rootfs/usr/share/brass/python/top.py:44`, `rootfs/usr/share/brass/python/top.py:47`, `rootfs/usr/share/brass/python/top.py:50` … (15) |
| `LV_OBJ_FLAG_IGNORE_LAYOUT` | `rootfs/usr/share/brass/python/lv_const.py:30` |
| `LV_OBJ_FLAG_LAYOUT_1` | `rootfs/usr/share/brass/python/lv_const.py:33` |
| `LV_OBJ_FLAG_LAYOUT_2` | `rootfs/usr/share/brass/python/lv_const.py:34` |
| `LV_OBJ_FLAG_OVERFLOW_VISIBLE` | `rootfs/usr/share/brass/python/lv_const.py:32` |
| `LV_OBJ_FLAG_PRESS_LOCK` | `rootfs/usr/share/brass/python/lv_const.py:26` |
| `LV_OBJ_FLAG_SCROLLABLE` | `rootfs/usr/share/brass/python/bandinfo.py:12`, `rootfs/usr/share/brass/python/brass.py:20`, `rootfs/usr/share/brass/python/buttons.py:11`, `rootfs/usr/share/brass/python/clock.py:13`, `rootfs/usr/share/brass/python/info.py:12`, `rootfs/usr/share/brass/python/lv_const.py:16` … (18) |
| `LV_OBJ_FLAG_SCROLL_CHAIN` | `rootfs/usr/share/brass/python/lv_const.py:22` |
| `LV_OBJ_FLAG_SCROLL_CHAIN_HOR` | `rootfs/usr/share/brass/python/lv_const.py:20`, `rootfs/usr/share/brass/python/lv_const.py:22` |
| `LV_OBJ_FLAG_SCROLL_CHAIN_VER` | `rootfs/usr/share/brass/python/lv_const.py:21`, `rootfs/usr/share/brass/python/lv_const.py:22` |
| `LV_OBJ_FLAG_SCROLL_ELASTIC` | `rootfs/usr/share/brass/python/lv_const.py:17` |
| `LV_OBJ_FLAG_SCROLL_MOMENTUM` | `rootfs/usr/share/brass/python/lv_const.py:18` |
| `LV_OBJ_FLAG_SCROLL_ONE` | `rootfs/usr/share/brass/python/lv_const.py:19` |
| `LV_OBJ_FLAG_SCROLL_ON_FOCUS` | `rootfs/usr/share/brass/python/lv_const.py:23`, `src/dialog.c:163`, `src/dialog_sstv.c:191` |
| `LV_OBJ_FLAG_SCROLL_WITH_ARROW` | `rootfs/usr/share/brass/python/lv_const.py:24` |
| `LV_OBJ_FLAG_SEND_DRAW_TASK_EVENTS` | `src/dialog_ft8.c:1182` |
| `LV_OBJ_FLAG_SNAPPABLE` | `rootfs/usr/share/brass/python/lv_const.py:25` |
| `LV_OBJ_FLAG_USER_1` | `rootfs/usr/share/brass/python/lv_const.py:37` |
| `LV_OBJ_FLAG_USER_2` | `rootfs/usr/share/brass/python/lv_const.py:38` |
| `LV_OBJ_FLAG_USER_3` | `rootfs/usr/share/brass/python/lv_const.py:39` |
| `LV_OBJ_FLAG_USER_4` | `rootfs/usr/share/brass/python/lv_const.py:40` |
| `LV_OBJ_FLAG_WIDGET_1` | `rootfs/usr/share/brass/python/lv_const.py:35` |
| `LV_OBJ_FLAG_WIDGET_2` | `rootfs/usr/share/brass/python/lv_const.py:36` |
| `LV_OBJ_ID_AUTO_ASSIGN` | `lv_conf.h:575` |
| `LV_OBJ_STYLE_CACHE` | `lv_conf.h:566` |
| `LV_OPA_0` | `rootfs/usr/share/brass/python/lv_const.py:43`, `rootfs/usr/share/brass/python/style.py:49`, `rootfs/usr/share/brass/python/style.py:101` |
| `LV_OPA_10` | `rootfs/usr/share/brass/python/lv_const.py:44` |
| `LV_OPA_100` | `rootfs/usr/share/brass/python/lv_const.py:53` |
| `LV_OPA_20` | `rootfs/usr/share/brass/python/lv_const.py:45` |
| `LV_OPA_30` | `rootfs/usr/share/brass/python/lv_const.py:46` |
| `LV_OPA_40` | `rootfs/usr/share/brass/python/lv_const.py:47` |
| `LV_OPA_50` | `rootfs/usr/share/brass/python/lv_const.py:48`, `rootfs/usr/share/brass/python/style.py:69`, `rootfs/usr/share/brass/python/style.py:108`, `rootfs/usr/share/brass/python/style.py:423`, `rootfs/usr/share/brass/python/style.py:435` |
| `LV_OPA_60` | `rootfs/usr/share/brass/python/lv_const.py:49` |
| `LV_OPA_70` | `rootfs/usr/share/brass/python/lv_const.py:50`, `rootfs/usr/share/brass/python/style.py:56`, `rootfs/usr/share/brass/python/style.py:63`, `rootfs/usr/share/brass/python/style.py:185`, `rootfs/usr/share/brass/python/style.py:422` |
| `LV_OPA_80` | `rootfs/usr/share/brass/python/lv_const.py:51` |
| `LV_OPA_90` | `rootfs/usr/share/brass/python/lv_const.py:52`, `rootfs/usr/share/brass/python/style.py:107` |
| `LV_OPA_COVER` | `rootfs/usr/share/brass/python/lv_const.py:54`, `rootfs/usr/share/brass/python/style.py:32`, `rootfs/usr/share/brass/python/style.py:74`, `rootfs/usr/share/brass/python/style.py:80`, `rootfs/usr/share/brass/python/style.py:115`, `rootfs/usr/share/brass/python/style.py:125` … (38) |
| `LV_OPA_MAX` | `src/render/blend.c:104`, `src/render/blend.c:131`, `src/render/blend.c:216`, `src/render/blend.c:234`, `src/render/blend.c:276` |
| `LV_OPA_TRANSP` | `rootfs/usr/share/brass/python/lv_const.py:42`, `rootfs/usr/share/brass/python/style.py:124`, `rootfs/usr/share/brass/python/style.py:172`, `rootfs/usr/share/brass/python/style.py:193`, `rootfs/usr/share/brass/python/style.py:202`, `rootfs/usr/share/brass/python/style.py:211` … (25) |
| `LV_OS_CUSTOM` | `lv_conf.h:112` |
| `LV_OS_CUSTOM_INCLUDE` | `lv_conf.h:113` |
| `LV_OS_FREERTOS` | `lv_conf.h:115` |
| `LV_OS_NONE` | `lv_conf.h:110` |
| `LV_PART_ANY` | `rootfs/usr/share/brass/python/lv_const.py:10` |
| `LV_PART_BANDINFO_MARKER` | `src/widgets/lv_bandinfo.c:155`, `src/widgets/lv_bandinfo.c:156`, `src/widgets/lv_bandinfo.h:28` |
| `LV_PART_CURSOR` | `rootfs/usr/share/brass/python/lv_const.py:8`, `src/dialog.c:161`, `src/textarea_window.c:116` |
| `LV_PART_CUSTOM_FIRST` | `rootfs/usr/share/brass/python/lv_const.py:9`, `rootfs/usr/share/brass/python/mic_meter.py:13`, `rootfs/usr/share/brass/python/mic_meter.py:14`, `rootfs/usr/share/brass/python/mic_meter.py:15`, `rootfs/usr/share/brass/python/mic_meter.py:16`, `rootfs/usr/share/brass/python/pwr_meter.py:13` … (24) |
| `LV_PART_INDICATOR` | `rootfs/usr/share/brass/python/bandinfo.py:16`, `rootfs/usr/share/brass/python/lv_const.py:3`, `rootfs/usr/share/brass/python/main_spectrum.py:19`, `rootfs/usr/share/brass/python/mic_meter.py:12`, `rootfs/usr/share/brass/python/pwr_meter.py:12`, `rootfs/usr/share/brass/python/rx_finder.py:13` … (31) |
| `LV_PART_ITEMS` | `rootfs/usr/share/brass/python/lv_const.py:6`, `src/dialog_bluetooth.c:91`, `src/dialog_ft8.c:1165`, `src/dialog_msg_cw.c:86`, `src/dialog_msg_cw.c:88`, `src/dialog_msg_cw.c:89` … (17) |
| `LV_PART_KNOB` | `rootfs/usr/share/brass/python/lv_const.py:4`, `src/dialog.c:204`, `src/dialog.c:207`, `src/dialog.c:221`, `src/dialog.c:224` |
| `LV_PART_MAIN` | `rootfs/usr/share/brass/python/bandinfo.py:15`, `rootfs/usr/share/brass/python/buttons.py:12`, `rootfs/usr/share/brass/python/buttons.py:20`, `rootfs/usr/share/brass/python/clock.py:14`, `rootfs/usr/share/brass/python/clock.py:17`, `rootfs/usr/share/brass/python/clock.py:21` … (76) |
| `LV_PART_METER_1` | `src/widgets/lv_xmeter.c:197`, `src/widgets/lv_xmeter.h:27` |
| `LV_PART_METER_2` | `src/widgets/lv_xmeter.c:199`, `src/widgets/lv_xmeter.h:28` |
| `LV_PART_METER_3` | `src/widgets/lv_xmeter.c:201`, `src/widgets/lv_xmeter.h:29` |
| `LV_PART_METER_4` | `src/widgets/lv_xmeter.c:203`, `src/widgets/lv_xmeter.h:30` |
| `LV_PART_RX_CQ` | `src/dialog_ft8.c:66`, `src/dialog_ft8.c:799`, `src/dialog_ft8.c:1169` |
| `LV_PART_RX_INFO` | `src/dialog_ft8.c:64`, `src/dialog_ft8.c:792`, `src/dialog_ft8.c:797`, `src/dialog_ft8.c:1167` |
| `LV_PART_RX_MSG` | `src/dialog_ft8.c:65`, `src/dialog_ft8.c:798`, `src/dialog_ft8.c:1168` |
| `LV_PART_RX_TO_ME` | `src/dialog_ft8.c:67`, `src/dialog_ft8.c:800`, `src/dialog_ft8.c:1170` |
| `LV_PART_SCROLLBAR` | `rootfs/usr/share/brass/python/lv_const.py:2` |
| `LV_PART_SELECTED` | `rootfs/usr/share/brass/python/lv_const.py:5`, `src/dialog.c:190` |
| `LV_PART_SPECTRUM_PEAK` | `src/widgets/lv_spectrum.c:295`, `src/widgets/lv_spectrum.h:32` |
| `LV_PART_TEXTAREA_PLACEHOLDER` | `src/textarea_window.c:115` |
| `LV_PART_TICKS` | `rootfs/usr/share/brass/python/bandinfo.py:17`, `rootfs/usr/share/brass/python/lv_const.py:7`, `rootfs/usr/share/brass/python/main_spectrum.py:20` |
| `LV_PART_TX_MSG` | `src/dialog_ft8.c:68`, `src/dialog_ft8.c:801`, `src/dialog_ft8.c:1171` |
| `LV_PPA_BURST_LENGTH` | `lv_conf.h:416` |
| `LV_PROFILER_BEGIN` | `lv_conf.h:1146` |
| `LV_PROFILER_BEGIN_TAG` | `lv_conf.h:1152` |
| `LV_PROFILER_BUILTIN_BEGIN` | `lv_conf.h:1146` |
| `LV_PROFILER_BUILTIN_BEGIN_TAG` | `lv_conf.h:1152` |
| `LV_PROFILER_BUILTIN_BUF_SIZE` | `lv_conf.h:1137` |
| `LV_PROFILER_BUILTIN_DEFAULT_ENABLE` | `lv_conf.h:1138` |
| `LV_PROFILER_BUILTIN_END` | `lv_conf.h:1149` |
| `LV_PROFILER_BUILTIN_END_TAG` | `lv_conf.h:1155` |
| `LV_PROFILER_CACHE` | `lv_conf.h:1185` |
| `LV_PROFILER_DECODER` | `lv_conf.h:1170` |
| `LV_PROFILER_DRAW` | `lv_conf.h:1164` |
| `LV_PROFILER_END` | `lv_conf.h:1149` |
| `LV_PROFILER_END_TAG` | `lv_conf.h:1155` |
| `LV_PROFILER_EVENT` | `lv_conf.h:1188` |
| `LV_PROFILER_FONT` | `lv_conf.h:1173` |
| `LV_PROFILER_FS` | `lv_conf.h:1176` |
| `LV_PROFILER_INCLUDE` | `lv_conf.h:1143` |
| `LV_PROFILER_INDEV` | `lv_conf.h:1167` |
| `LV_PROFILER_LAYOUT` | `lv_conf.h:1158` |
| `LV_PROFILER_REFR` | `lv_conf.h:1161` |
| `LV_PROFILER_STYLE` | `lv_conf.h:1179` |
| `LV_PROFILER_TIMER` | `lv_conf.h:1182` |
| `LV_QNX_BUF_COUNT` | `lv_conf.h:1441` |
| `LV_RADIUS_CIRCLE` | `rootfs/usr/share/brass/python/lv_const.py:65`, `rootfs/usr/share/brass/python/style.py:368`, `rootfs/usr/share/brass/python/style.py:387`, `rootfs/usr/share/brass/python/style.py:398` |
| `LV_RESULT_OK` | `src/main.c:105` |
| `LV_RES_OK` | `src/widgets/lv_bandinfo.c:102`, `src/widgets/lv_finder.c:233`, `src/widgets/lv_spectrum.c:276`, `src/widgets/lv_spectrum3d.c:313`, `src/widgets/lv_xmeter.c:156` |
| `LV_SDL_ACCELERATED` | `lv_conf.h:1275` |
| `LV_SDL_BUF_COUNT` | `lv_conf.h:1274` |
| `LV_SDL_DIRECT_EXIT` | `lv_conf.h:1277` |
| `LV_SDL_FULLSCREEN` | `lv_conf.h:1276` |
| `LV_SDL_INCLUDE_PATH` | `lv_conf.h:1272` |
| `LV_SDL_MOUSEWHEEL_MODE` | `lv_conf.h:1278` |
| `LV_SDL_MOUSEWHEEL_MODE_ENCODER` | `lv_conf.h:1278` |
| `LV_SDL_RENDER_MODE` | `lv_conf.h:1273` |
| `LV_SIZE_CONTENT` | `src/dialog_sstv.c:180` |
| `LV_SLIDER_MODE_RANGE` | `src/dialog_settings.c:532` |
| `LV_SMETER_LABELS` | `src/widgets/lv_xmeter.c:35`, `src/widgets/lv_xmeter.c:110`, `src/widgets/lv_xmeter.c:147`, `src/widgets/lv_xmeter.c:220`, `src/widgets/lv_xmeter.h:24` |
| `LV_SPAN_SNIPPET_STACK_SIZE` | `lv_conf.h:840` |
| `LV_SPECTRUM3D_H` | `src/widgets/lv_spectrum3d.h:7`, `src/widgets/lv_spectrum3d.h:8` |
| `LV_SPECTRUM_H` | `src/widgets/lv_spectrum.h:7`, `src/widgets/lv_spectrum.h:8` |
| `LV_STATE_ANY` | `src/dialog_msg_cw.c:79` |
| `LV_STATE_CHECKED` | `src/dialog.c:223`, `src/dialog.c:224`, `src/dialog_settings.c:60`, `src/dialog_settings.c:86` |
| `LV_STATE_DEFAULT` | `src/dialog.c:158` |
| `LV_STATE_DISABLED` | `src/dialog_audio_settings.c:131`, `src/dialog_audio_settings.c:141`, `src/dialog_audio_settings.c:151` |
| `LV_STATE_EDITED` | `src/dialog.c:160`, `src/dialog.c:161`, `src/dialog.c:206`, `src/dialog.c:207`, `src/dialog_bluetooth.c:91`, `src/dialog_msg_cw.c:95` … (10) |
| `LV_STATE_FOCUSED` | `src/dialog.c:159`, `src/dialog_ft8.c:1165`, `src/textarea_window.c:139` |
| `LV_STDARG_INCLUDE` | `lv_conf.h:68` |
| `LV_STDBOOL_INCLUDE` | `lv_conf.h:65` |
| `LV_STDDEF_INCLUDE` | `lv_conf.h:64` |
| `LV_STDINT_INCLUDE` | `lv_conf.h:63` |
| `LV_STDLIB_BUILTIN` | `lv_conf.h:61`, `lv_conf.h:70` |
| `LV_STDLIB_CLIB` | `lv_conf.h:43`, `lv_conf.h:52` |
| `LV_ST_LTDC_USE_DMA2D_FLUSH` | `lv_conf.h:1410` |
| `LV_SYMBOL_BATTERY_1` | `rootfs/usr/share/brass/python/lv_const.py:70` |
| `LV_SYMBOL_BATTERY_2` | `rootfs/usr/share/brass/python/lv_const.py:69` |
| `LV_SYMBOL_BATTERY_3` | `rootfs/usr/share/brass/python/lv_const.py:68` |
| `LV_SYMBOL_BATTERY_EMPTY` | `rootfs/usr/share/brass/python/lv_const.py:71` |
| `LV_SYMBOL_BATTERY_FULL` | `rootfs/usr/share/brass/python/clock.py:22`, `rootfs/usr/share/brass/python/lv_const.py:67` |
| `LV_SYSMON_GET_IDLE` | `lv_conf.h:1102` |
| `LV_SYSMON_GET_PROC_IDLE` | `lv_conf.h:1108` |
| `LV_SYSMON_PROC_IDLE_AVAILABLE` | `lv_conf.h:1104`, `lv_conf.h:1105` |
| `LV_TABLE_CELL_NONE` | `src/dialog_bluetooth.c:212`, `src/dialog_msg_cw.c:167`, `src/dialog_msg_cw.c:258`, `src/dialog_msg_voice.c:186`, `src/dialog_recorder.c:140` |
| `LV_TEST_SCREENSHOT_CREATE_REFERENCE_IMAGE` | `lv_conf.h:1254` |
| `LV_TEXTAREA_DEF_PWD_SHOW_TIME` | `lv_conf.h:855` |
| `LV_TEXT_ALIGN_AUTO` | `rootfs/usr/share/brass/python/lv_const.py:56` |
| `LV_TEXT_ALIGN_CENTER` | `rootfs/usr/share/brass/python/lv_const.py:58`, `rootfs/usr/share/brass/python/style.py:130`, `rootfs/usr/share/brass/python/style.py:147`, `rootfs/usr/share/brass/python/style.py:163`, `rootfs/usr/share/brass/python/style.py:210`, `rootfs/usr/share/brass/python/style.py:438` … (7) |
| `LV_TEXT_ALIGN_LEFT` | `rootfs/usr/share/brass/python/lv_const.py:57`, `rootfs/usr/share/brass/python/style.py:135`, `rootfs/usr/share/brass/python/style.py:248` |
| `LV_TEXT_ALIGN_RIGHT` | `rootfs/usr/share/brass/python/lv_const.py:59`, `rootfs/usr/share/brass/python/style.py:140`, `src/dialog_ft8.c:812` |
| `LV_THEME_DEFAULT_DARK` | `lv_conf.h:873` |
| `LV_THEME_DEFAULT_GROW` | `lv_conf.h:876` |
| `LV_THEME_DEFAULT_TRANSITION_TIME` | `lv_conf.h:879` |
| `LV_THREAD_PRIO_HIGH` | `lv_conf.h:166` |
| `LV_TINY_TTF_CACHE_GLYPH_CNT` | `lv_conf.h:1039` |
| `LV_TINY_TTF_CACHE_KERNING_CNT` | `lv_conf.h:1040` |
| `LV_TINY_TTF_FILE_SUPPORT` | `lv_conf.h:1038` |
| `LV_TRACE_OBJ_CREATE` | `src/widgets/lv_bandinfo.c:87`, `src/widgets/lv_bandinfo.c:94`, `src/widgets/lv_finder.c:211`, `src/widgets/lv_finder.c:225`, `src/widgets/lv_hiding.c:106`, `src/widgets/lv_hiding.c:120` … (12) |
| `LV_TXT_BREAK_CHARS` | `lv_conf.h:723` |
| `LV_TXT_COLOR_CMD` | `lv_conf.h:754` |
| `LV_TXT_ENC` | `lv_conf.h:720` |
| `LV_TXT_ENC_UTF8` | `lv_conf.h:720` |
| `LV_TXT_LINE_BREAK_LONG_LEN` | `lv_conf.h:727` |
| `LV_TXT_LINE_BREAK_LONG_POST_MIN_LEN` | `lv_conf.h:735` |
| `LV_TXT_LINE_BREAK_LONG_PRE_MIN_LEN` | `lv_conf.h:731` |
| `LV_UEFI_USE_MEMORY_SERVICES` | `lv_conf.h:1423` |
| `LV_UNUSED` | `lv_drivers/indev/libinput.c:480`, `lv_drivers/indev/libinput.c:487`, `src/dialog_ft8.c:1297`, `src/python/python_lv.c:24`, `src/render/draw_img_decoded.c:110`, `src/render/draw_img_decoded.c:111` … (23) |
| `LV_USE_3DTEXTURE` | `lv_conf.h:862` |
| `LV_USE_ANIMIMG` | `lv_conf.h:771` |
| `LV_USE_ARABIC_PERSIAN_CHARS` | `lv_conf.h:751` |
| `LV_USE_ARC` | `lv_conf.h:773` |
| `LV_USE_ARCLABEL` | `lv_conf.h:775` |
| `LV_USE_ASSERT_MALLOC` | `lv_conf.h:507` |
| `LV_USE_ASSERT_MEM_INTEGRITY` | `lv_conf.h:509` |
| `LV_USE_ASSERT_NULL` | `lv_conf.h:506` |
| `LV_USE_ASSERT_OBJ` | `lv_conf.h:510` |
| `LV_USE_ASSERT_STYLE` | `lv_conf.h:508` |
| `LV_USE_BAR` | `lv_conf.h:777` |
| `LV_USE_BARCODE` | `lv_conf.h:1021` |
| `LV_USE_BIDI` | `lv_conf.h:740`, `lv_conf.h:741` |
| `LV_USE_BMP` | `lv_conf.h:988` |
| `LV_USE_BUTTON` | `lv_conf.h:779` |
| `LV_USE_BUTTONMATRIX` | `lv_conf.h:781` |
| `LV_USE_CALENDAR` | `lv_conf.h:783`, `lv_conf.h:784` |
| `LV_USE_CALENDAR_CHINESE` | `lv_conf.h:795` |
| `LV_USE_CALENDAR_HEADER_ARROW` | `lv_conf.h:793` |
| `LV_USE_CALENDAR_HEADER_DROPDOWN` | `lv_conf.h:794` |
| `LV_USE_CANVAS` | `lv_conf.h:798` |
| `LV_USE_CHART` | `lv_conf.h:800` |
| `LV_USE_CHECKBOX` | `lv_conf.h:802` |
| `LV_USE_COLOR_FILTER` | `lv_conf.h:1263` |
| `LV_USE_DEMO_BENCHMARK` | `lv_conf.h:1469`, `lv_conf.h:1471` |
| `LV_USE_DEMO_EBIKE` | `lv_conf.h:1510`, `lv_conf.h:1511` |
| `LV_USE_DEMO_FLEX_LAYOUT` | `lv_conf.h:1504` |
| `LV_USE_DEMO_GLTF` | `lv_conf.h:1497` |
| `LV_USE_DEMO_HIGH_RES` | `lv_conf.h:1516` |
| `LV_USE_DEMO_KEYPAD_AND_ENCODER` | `lv_conf.h:1466` |
| `LV_USE_DEMO_MULTILANG` | `lv_conf.h:1507` |
| `LV_USE_DEMO_MUSIC` | `lv_conf.h:1484`, `lv_conf.h:1485` |
| `LV_USE_DEMO_RENDER` | `lv_conf.h:1478` |
| `LV_USE_DEMO_SMARTWATCH` | `lv_conf.h:1519` |
| `LV_USE_DEMO_STRESS` | `lv_conf.h:1481` |
| `LV_USE_DEMO_VECTOR_GRAPHIC` | `lv_conf.h:1494` |
| `LV_USE_DEMO_WIDGETS` | `lv_conf.h:1463` |
| `LV_USE_DRAW_ARM2D_SYNC` | `lv_conf.h:198` |
| `LV_USE_DRAW_DAVE2D` | `lv_conf.h:313` |
| `LV_USE_DRAW_DMA2D` | `lv_conf.h:396`, `lv_conf.h:397` |
| `LV_USE_DRAW_DMA2D_INTERRUPT` | `lv_conf.h:403` |
| `LV_USE_DRAW_EVE` | `lv_conf.h:420`, `lv_conf.h:421` |
| `LV_USE_DRAW_G2D` | `lv_conf.h:294`, `lv_conf.h:303` |
| `LV_USE_DRAW_NANOVG` | `lv_conf.h:434`, `lv_conf.h:435` |
| `LV_USE_DRAW_OPENGLES` | `lv_conf.h:407`, `lv_conf.h:408` |
| `LV_USE_DRAW_PXP` | `lv_conf.h:275`, `lv_conf.h:280` |
| `LV_USE_DRAW_SDL` | `lv_conf.h:316` |
| `LV_USE_DRAW_SW` | `lv_conf.h:168`, `lv_conf.h:169` |
| `LV_USE_DRAW_SW_ASM` | `lv_conf.h:221`, `lv_conf.h:223` |
| `LV_USE_DRAW_SW_COMPLEX_GRADIENTS` | `lv_conf.h:228` |
| `LV_USE_DRAW_VG_LITE` | `lv_conf.h:319`, `lv_conf.h:320` |
| `LV_USE_DROPDOWN` | `lv_conf.h:804` |
| `LV_USE_EVDEV` | `lv_conf.h:1373` |
| `LV_USE_EXT_DATA` | `lv_conf.h:1445` |
| `LV_USE_FFMPEG` | `lv_conf.h:1080`, `lv_conf.h:1081` |
| `LV_USE_FILE_EXPLORER` | `lv_conf.h:1226`, `lv_conf.h:1227` |
| `LV_USE_FLEX` | `lv_conf.h:894` |
| `LV_USE_FLOAT` | `lv_conf.h:636` |
| `LV_USE_FONT_COMPRESSED` | `lv_conf.h:705` |
| `LV_USE_FONT_MANAGER` | `lv_conf.h:1236`, `lv_conf.h:1237` |
| `LV_USE_FONT_PLACEHOLDER` | `lv_conf.h:708` |
| `LV_USE_FRAGMENT` | `lv_conf.h:1198` |
| `LV_USE_FREERTOS_TASK_NOTIFY` | `lv_conf.h:121` |
| `LV_USE_FREETYPE` | `lv_conf.h:1024`, `lv_conf.h:1025` |
| `LV_USE_FS_ARDUINO_ESP_LITTLEFS` | `lv_conf.h:957`, `lv_conf.h:958` |
| `LV_USE_FS_ARDUINO_SD` | `lv_conf.h:964`, `lv_conf.h:965` |
| `LV_USE_FS_FATFS` | `lv_conf.h:936`, `lv_conf.h:937` |
| `LV_USE_FS_FROGFS` | `lv_conf.h:976`, `lv_conf.h:977` |
| `LV_USE_FS_LITTLEFS` | `lv_conf.h:950`, `lv_conf.h:951` |
| `LV_USE_FS_MEMFS` | `lv_conf.h:944`, `lv_conf.h:945` |
| `LV_USE_FS_POSIX` | `lv_conf.h:920`, `lv_conf.h:921` |
| `LV_USE_FS_STDIO` | `lv_conf.h:912`, `lv_conf.h:913` |
| `LV_USE_FS_UEFI` | `lv_conf.h:971`, `lv_conf.h:972` |
| `LV_USE_FS_WIN32` | `lv_conf.h:928`, `lv_conf.h:929` |
| `LV_USE_FT81X` | `lv_conf.h:1394` |
| `LV_USE_G2D` | `lv_conf.h:290`, `lv_conf.h:292` |
| `LV_USE_G2D_ASSERT` | `lv_conf.h:309` |
| `LV_USE_G2D_DRAW_THREAD` | `lv_conf.h:305` |
| `LV_USE_GENERIC_MIPI` | `lv_conf.h:1398`, `lv_conf.h:1400` |
| `LV_USE_GESTURE_RECOGNITION` | `lv_conf.h:593` |
| `LV_USE_GIF` | `lv_conf.h:1002`, `lv_conf.h:1003` |
| `LV_USE_GLFW` | `lv_conf.h:1435` |
| `LV_USE_GLTF` | `lv_conf.h:1047` |
| `LV_USE_GRID` | `lv_conf.h:897` |
| `LV_USE_GRIDNAV` | `lv_conf.h:1195` |
| `LV_USE_GSTREAMER` | `lv_conf.h:1009` |
| `LV_USE_ILI9341` | `lv_conf.h:1393`, `lv_conf.h:1397` |
| `LV_USE_IMAGE` | `lv_conf.h:806` |
| `LV_USE_IMAGEBUTTON` | `lv_conf.h:808` |
| `LV_USE_IME_PINYIN` | `lv_conf.h:1208`, `lv_conf.h:1209` |
| `LV_USE_IMGFONT` | `lv_conf.h:1201` |
| `LV_USE_KEYBOARD` | `lv_conf.h:810` |
| `LV_USE_LABEL` | `lv_conf.h:812`, `lv_conf.h:813` |
| `LV_USE_LAYER_DEBUG` | `lv_conf.h:524` |
| `LV_USE_LED` | `lv_conf.h:819` |
| `LV_USE_LIBINPUT` | `lv_conf.h:1376`, `lv_conf.h:1378` |
| `LV_USE_LIBJPEG_TURBO` | `lv_conf.h:996` |
| `LV_USE_LIBPNG` | `lv_conf.h:985` |
| `LV_USE_LIBWEBP` | `lv_conf.h:999` |
| `LV_USE_LINE` | `lv_conf.h:821` |
| `LV_USE_LINUX_DRM` | `lv_conf.h:1350`, `lv_conf.h:1352` |
| `LV_USE_LINUX_DRM_GBM_BUFFERS` | `lv_conf.h:1358` |
| `LV_USE_LINUX_FBDEV` | `lv_conf.h:1299`, `lv_conf.h:1300` |
| `LV_USE_LIST` | `lv_conf.h:823` |
| `LV_USE_LODEPNG` | `lv_conf.h:982` |
| `LV_USE_LOG` | `lv_conf.h:460`, `lv_conf.h:461` |
| `LV_USE_LOTTIE` | `lv_conf.h:825` |
| `LV_USE_LOVYAN_GFX` | `lv_conf.h:1365`, `lv_conf.h:1367` |
| `LV_USE_LZ4_EXTERNAL` | `lv_conf.h:1070` |
| `LV_USE_LZ4_INTERNAL` | `lv_conf.h:1067` |
| `LV_USE_MATRIX` | `lv_conf.h:640` |
| `LV_USE_MEM_MONITOR` | `lv_conf.h:1124`, `lv_conf.h:1125` |
| `LV_USE_MEM_MONITOR_POS` | `lv_conf.h:1126` |
| `LV_USE_MENU` | `lv_conf.h:827` |
| `LV_USE_MONKEY` | `lv_conf.h:1192` |
| `LV_USE_MSGBOX` | `lv_conf.h:829` |
| `LV_USE_NANOVG` | `lv_conf.h:1064` |
| `LV_USE_NATIVE_HELIUM_ASM` | `lv_conf.h:201` |
| `LV_USE_NEMA_GFX` | `lv_conf.h:233`, `lv_conf.h:235` |
| `LV_USE_NEMA_HAL` | `lv_conf.h:250`, `lv_conf.h:251` |
| `LV_USE_NEMA_LIB` | `lv_conf.h:245` |
| `LV_USE_NEMA_VG` | `lv_conf.h:262`, `lv_conf.h:263` |
| `LV_USE_NUTTX` | `lv_conf.h:1309`, `lv_conf.h:1311` |
| `LV_USE_NUTTX_CUSTOM_INIT` | `lv_conf.h:1320` |
| `LV_USE_NUTTX_INDEPENDENT_IMAGE_HEAP` | `lv_conf.h:1312` |
| `LV_USE_NUTTX_LCD` | `lv_conf.h:1323`, `lv_conf.h:1324` |
| `LV_USE_NUTTX_LIBUV` | `lv_conf.h:1317` |
| `LV_USE_NUTTX_MOUSE` | `lv_conf.h:1336` |
| `LV_USE_NUTTX_MOUSE_MOVE_STEP` | `lv_conf.h:1339` |
| `LV_USE_NUTTX_TOUCHSCREEN` | `lv_conf.h:1330` |
| `LV_USE_NUTTX_TRACE_FILE` | `lv_conf.h:1342`, `lv_conf.h:1343` |
| `LV_USE_NV3007` | `lv_conf.h:1395`, `lv_conf.h:1397` |
| `LV_USE_NXP_ELCDIF` | `lv_conf.h:1414` |
| `LV_USE_OBJ_ID` | `lv_conf.h:569`, `lv_conf.h:575` |
| `LV_USE_OBJ_ID_BUILTIN` | `lv_conf.h:583` |
| `LV_USE_OBJ_NAME` | `lv_conf.h:572` |
| `LV_USE_OBJ_PROPERTY` | `lv_conf.h:586` |
| `LV_USE_OBJ_PROPERTY_NAME` | `lv_conf.h:589` |
| `LV_USE_OBSERVER` | `lv_conf.h:1204` |
| `LV_USE_OPENGLES` | `lv_conf.h:1429`, `lv_conf.h:1430` |
| `LV_USE_OPENGLES_DEBUG` | `lv_conf.h:1431` |
| `LV_USE_OS` | `lv_conf.h:110`, `lv_conf.h:112`, `lv_conf.h:115`, `lv_conf.h:280`, `lv_conf.h:303` |
| `LV_USE_PARALLEL_DRAW_DEBUG` | `lv_conf.h:530` |
| `LV_USE_PERF_MONITOR` | `lv_conf.h:1113`, `lv_conf.h:1114` |
| `LV_USE_PERF_MONITOR_LOG_MODE` | `lv_conf.h:1118` |
| `LV_USE_PERF_MONITOR_POS` | `lv_conf.h:1115` |
| `LV_USE_PPA` | `lv_conf.h:413`, `lv_conf.h:414` |
| `LV_USE_PPA_IMG` | `lv_conf.h:415` |
| `LV_USE_PRIVATE_API` | `lv_conf.h:643`, `lv_conf.h:644` |
| `LV_USE_PROFILER` | `lv_conf.h:1131`, `lv_conf.h:1132` |
| `LV_USE_PROFILER_BUILTIN` | `lv_conf.h:1134`, `lv_conf.h:1135` |
| `LV_USE_PROFILER_BUILTIN_POSIX` | `lv_conf.h:1139` |
| `LV_USE_PXP` | `lv_conf.h:271`, `lv_conf.h:273` |
| `LV_USE_PXP_ASSERT` | `lv_conf.h:286` |
| `LV_USE_PXP_DRAW_THREAD` | `lv_conf.h:282` |
| `LV_USE_QNX` | `lv_conf.h:1439`, `lv_conf.h:1440` |
| `LV_USE_QRCODE` | `lv_conf.h:1018` |
| `LV_USE_REFR_DEBUG` | `lv_conf.h:521` |
| `LV_USE_RENESAS_GLCDC` | `lv_conf.h:1404` |
| `LV_USE_RLE` | `lv_conf.h:1015` |
| `LV_USE_RLOTTIE` | `lv_conf.h:1044` |
| `LV_USE_ROLLER` | `lv_conf.h:831` |
| `LV_USE_ROTATE_G2D` | `lv_conf.h:297` |
| `LV_USE_ROTATE_PXP` | `lv_conf.h:278` |
| `LV_USE_SCALE` | `lv_conf.h:833` |
| `LV_USE_SDL` | `lv_conf.h:1270`, `lv_conf.h:1271` |
| `LV_USE_SLIDER` | `lv_conf.h:835` |
| `LV_USE_SNAPSHOT` | `lv_conf.h:1096` |
| `LV_USE_SPAN` | `lv_conf.h:837`, `lv_conf.h:838` |
| `LV_USE_SPINBOX` | `lv_conf.h:843` |
| `LV_USE_SPINNER` | `lv_conf.h:845` |
| `LV_USE_ST7735` | `lv_conf.h:1390`, `lv_conf.h:1397` |
| `LV_USE_ST7789` | `lv_conf.h:1391`, `lv_conf.h:1397` |
| `LV_USE_ST7796` | `lv_conf.h:1392`, `lv_conf.h:1397` |
| `LV_USE_STDLIB_MALLOC` | `lv_conf.h:43`, `lv_conf.h:70` |
| `LV_USE_STDLIB_SPRINTF` | `lv_conf.h:61` |
| `LV_USE_STDLIB_STRING` | `lv_conf.h:52` |
| `LV_USE_ST_LTDC` | `lv_conf.h:1407`, `lv_conf.h:1408` |
| `LV_USE_SVG` | `lv_conf.h:1074` |
| `LV_USE_SVG_ANIMATION` | `lv_conf.h:1075` |
| `LV_USE_SVG_DEBUG` | `lv_conf.h:1076` |
| `LV_USE_SWITCH` | `lv_conf.h:847` |
| `LV_USE_SYSMON` | `lv_conf.h:1099`, `lv_conf.h:1100` |
| `LV_USE_TABLE` | `lv_conf.h:849` |
| `LV_USE_TABVIEW` | `lv_conf.h:851` |
| `LV_USE_TEST` | `lv_conf.h:1245`, `lv_conf.h:1246` |
| `LV_USE_TEST_SCREENSHOT_COMPARE` | `lv_conf.h:1250`, `lv_conf.h:1252` |
| `LV_USE_TEXTAREA` | `lv_conf.h:853`, `lv_conf.h:854` |
| `LV_USE_TFT_ESPI` | `lv_conf.h:1362` |
| `LV_USE_THEME_DEFAULT` | `lv_conf.h:870`, `lv_conf.h:871` |
| `LV_USE_THEME_MONO` | `lv_conf.h:886` |
| `LV_USE_THEME_SIMPLE` | `lv_conf.h:883` |
| `LV_USE_THORVG_EXTERNAL` | `lv_conf.h:1061` |
| `LV_USE_THORVG_INTERNAL` | `lv_conf.h:1057` |
| `LV_USE_TILEVIEW` | `lv_conf.h:858` |
| `LV_USE_TINY_TTF` | `lv_conf.h:1035`, `lv_conf.h:1036` |
| `LV_USE_TJPGD` | `lv_conf.h:992` |
| `LV_USE_TRANSLATION` | `lv_conf.h:1260` |
| `LV_USE_UEFI` | `lv_conf.h:1420`, `lv_conf.h:1421` |
| `LV_USE_UEFI_INCLUDE` | `lv_conf.h:1422` |
| `LV_USE_VECTOR_GRAPHIC` | `lv_conf.h:1053` |
| `LV_USE_VG_LITE_DRIVER` | `lv_conf.h:358`, `lv_conf.h:359` |
| `LV_USE_VG_LITE_THORVG` | `lv_conf.h:373`, `lv_conf.h:374` |
| `LV_USE_WAYLAND` | `lv_conf.h:1293`, `lv_conf.h:1294` |
| `LV_USE_WIN` | `lv_conf.h:860` |
| `LV_USE_WINDOWS` | `lv_conf.h:1417` |
| `LV_USE_X11` | `lv_conf.h:1282`, `lv_conf.h:1283` |
| `LV_VG_LITE_BITMAP_FONT_CACHE_CNT` | `lv_conf.h:343` |
| `LV_VG_LITE_DISABLE_BLIT_RECT_OFFSET` | `lv_conf.h:349` |
| `LV_VG_LITE_DISABLE_LINEAR_GRADIENT_EXT` | `lv_conf.h:352` |
| `LV_VG_LITE_DISABLE_VLC_OP_CLOSE` | `lv_conf.h:346` |
| `LV_VG_LITE_FLUSH_MAX_COUNT` | `lv_conf.h:328` |
| `LV_VG_LITE_GRAD_CACHE_CNT` | `lv_conf.h:337` |
| `LV_VG_LITE_HAL_GPU_BASE_ADDRESS` | `lv_conf.h:368` |
| `LV_VG_LITE_HAL_GPU_REVISION` | `lv_conf.h:364` |
| `LV_VG_LITE_HAL_GPU_SERIES` | `lv_conf.h:361` |
| `LV_VG_LITE_PATH_DUMP_MAX_LEN` | `lv_conf.h:355` |
| `LV_VG_LITE_STROKE_CACHE_CNT` | `lv_conf.h:340` |
| `LV_VG_LITE_THORVG_16PIXELS_ALIGN` | `lv_conf.h:385` |
| `LV_VG_LITE_THORVG_BUF_ADDR_ALIGN` | `lv_conf.h:388` |
| `LV_VG_LITE_THORVG_LINEAR_GRADIENT_EXT_SUPPORT` | `lv_conf.h:382` |
| `LV_VG_LITE_THORVG_LVGL_BLEND_SUPPORT` | `lv_conf.h:376` |
| `LV_VG_LITE_THORVG_THREAD_RENDER` | `lv_conf.h:391` |
| `LV_VG_LITE_THORVG_YUV_SUPPORT` | `lv_conf.h:379` |
| `LV_VG_LITE_USE_ASSERT` | `lv_conf.h:325` |
| `LV_VG_LITE_USE_BOX_SHADOW` | `lv_conf.h:333` |
| `LV_VG_LITE_USE_GPU_INIT` | `lv_conf.h:322` |
| `LV_WATERFALL_H` | `src/widgets/lv_waterfall.h:7`, `src/widgets/lv_waterfall.h:8` |
| `LV_WAYLAND_DIRECT_EXIT` | `lv_conf.h:1295` |
| `LV_WIDGETS_HAS_DEFAULT_VALUE` | `lv_conf.h:769` |
| `LV_X11_DIRECT_EXIT` | `lv_conf.h:1284` |
| `LV_X11_DOUBLE_BUFFER` | `lv_conf.h:1285` |
| `LV_X11_RENDER_MODE_DIRECT` | `lv_conf.h:1288` |
| `LV_X11_RENDER_MODE_FULL` | `lv_conf.h:1289` |
| `LV_X11_RENDER_MODE_PARTIAL` | `lv_conf.h:1287` |
| `LV_XMETER_H` | `src/widgets/lv_xmeter.h:7`, `src/widgets/lv_xmeter.h:8` |
| `_lv_area_intersect` | `src/render/blend.c:51` |
| `_lv_draw_ctx_t` | `src/render/blend.c:34`, `src/render/blend.h:14`, `src/render/draw_img_decoded.c:17`, `src/render/draw_img_decoded.h:15` |
| `_lv_refr_get_disp_refreshing` | `src/render/blend.c:53`, `src/render/draw_img_decoded.c:11` |
| `lv_anim_delete` | `src/dialog_ft8.c:849`, `src/widgets/lv_hiding.c:131` |
| `lv_anim_get_user_data` | `src/widgets/lv_hiding.c:99` |
| `lv_anim_init` | `src/dialog_ft8.c:1192`, `src/pannel.c:129`, `src/widgets/lv_hiding.c:113` |
| `lv_anim_set_exec_cb` | `src/dialog_ft8.c:1195`, `src/pannel.c:132`, `src/widgets/lv_hiding.c:116` |
| `lv_anim_set_ready_cb` | `src/dialog_ft8.c:1196`, `src/pannel.c:133`, `src/widgets/lv_hiding.c:117` |
| `lv_anim_set_time` | `src/dialog_ft8.c:1194`, `src/pannel.c:131`, `src/widgets/lv_hiding.c:115` |
| `lv_anim_set_user_data` | `src/widgets/lv_hiding.c:118` |
| `lv_anim_set_values` | `src/dialog_ft8.c:1074`, `src/dialog_ft8.c:1104`, `src/pannel.c:36`, `src/pannel.c:177`, `src/widgets/lv_hiding.c:70`, `src/widgets/lv_hiding.c:89` |
| `lv_anim_set_var` | `src/dialog_ft8.c:1193`, `src/pannel.c:130`, `src/widgets/lv_hiding.c:114` |
| `lv_anim_start` | `src/dialog_ft8.c:1075`, `src/dialog_ft8.c:1105`, `src/pannel.c:37`, `src/pannel.c:178`, `src/widgets/lv_hiding.c:71`, `src/widgets/lv_hiding.c:90` |
| `lv_anim_t` | `src/dialog_ft8.c:143`, `src/dialog_ft8.c:1083`, `src/pannel.c:29`, `src/pannel.c:47`, `src/widgets/lv_hiding.c:98`, `src/widgets/lv_hiding_private.h:9` |
| `lv_area_copy` | `src/render/draw_img_decoded.c:24`, `src/render/draw_img_decoded.c:88` |
| `lv_area_get_height` | `src/render/blend.c:98`, `src/render/blend.c:210`, `src/render/draw_img_decoded.c:50`, `src/render/draw_img_decoded.c:51`, `src/render/draw_img_decoded.c:125` |
| `lv_area_get_size` | `src/render/draw_img_decoded.c:55` |
| `lv_area_get_width` | `src/render/blend.c:47`, `src/render/blend.c:62`, `src/render/blend.c:71`, `src/render/blend.c:97`, `src/render/blend.c:209`, `src/render/draw_img_decoded.c:49` … (9) |
| `lv_area_move` | `src/render/blend.c:77`, `src/render/draw_img_decoded.c:89` |
| `lv_area_t` | `lv_drivers/display/fbdev.c:175`, `lv_drivers/display/fbdev.h:45`, `src/dialog_ft8.c:806`, `src/dialog_swrscan.c:126`, `src/dialog_swrscan.c:139`, `src/render/blend.c:24` … (27) |
| `lv_async_call` | `src/keyboard.c:101` |
| `lv_async_call_cancel` | `src/keyboard.c:71` |
| `lv_bandinfo` | `src/python/python_lv_bandinfo.c:12`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_bandinfo.c:12` |
| `lv_bandinfo_class` | `src/widgets/lv_bandinfo.c:27`, `src/widgets/lv_bandinfo.c:40`, `src/widgets/lv_bandinfo.h:31` |
| `lv_bandinfo_constructor` | `src/widgets/lv_bandinfo.c:33`, `src/widgets/lv_bandinfo.c:41`, `src/widgets/lv_bandinfo.c:85` |
| `lv_bandinfo_create` | `src/python/python_lv_bandinfo.c:24`, `src/widgets/lv_bandinfo.c:51`, `src/widgets/lv_bandinfo.h:37` |
| `lv_bandinfo_event` | `src/widgets/lv_bandinfo.c:34`, `src/widgets/lv_bandinfo.c:43`, `src/widgets/lv_bandinfo.c:97` |
| `lv_bandinfo_set_center` | `src/python/python_lv_bandinfo.c:49`, `src/widgets/lv_bandinfo.c:72`, `src/widgets/lv_bandinfo.h:44` |
| `lv_bandinfo_set_span` | `src/python/python_lv_bandinfo.c:36`, `src/widgets/lv_bandinfo.c:63`, `src/widgets/lv_bandinfo.h:43` |
| `lv_bandinfo_t` | `src/widgets/lv_bandinfo.c:18`, `src/widgets/lv_bandinfo.c:44`, `src/widgets/lv_bandinfo.c:66`, `src/widgets/lv_bandinfo.c:75`, `src/widgets/lv_bandinfo.c:89`, `src/widgets/lv_bandinfo.c:114` … (7) |
| `lv_btn_create` | `src/python/python_lv_btn.c:22` |
| `lv_color_black` | `src/dialog_msg_cw.c:95`, `src/render/blend.c:112` |
| `lv_color_darken` | `src/widgets/lv_spectrum3d.c:377` |
| `lv_color_hex` | `src/dialog_sstv.c:119`, `src/dialog_sstv.c:126`, `src/dialog_sstv.c:182`, `src/dialog_sstv.c:185`, `src/dialog_swrscan.c:151`, `src/python/python_lv_style.c:44` … (11) |
| `lv_color_mix` | `src/widgets/lv_spectrum3d.c:96`, `src/widgets/lv_waterfall.c:99` |
| `lv_color_mix_premult` | `src/render/blend.c:123` |
| `lv_color_premult` | `src/render/blend.c:116` |
| `lv_color_t` | `lv_drivers/display/fbdev.c:175`, `lv_drivers/display/fbdev.h:45`, `src/python/python_lv_grad.c:57`, `src/python/python_lv_object.c:355`, `src/render/blend.c:12`, `src/render/blend.c:13` … (29) |
| `lv_color_to_u32` | `src/widgets/lv_waterfall.c:274` |
| `lv_color_white` | `src/dialog_msg_cw.c:89`, `src/dialog_msg_cw.c:96`, `src/dialog_swrscan.c:146`, `src/dialog_swrscan.c:212` |
| `lv_conf` | `lv_drv_conf.h:15` |
| `lv_const` | `rootfs/usr/share/brass/python/bandinfo.py:3`, `rootfs/usr/share/brass/python/brass.py:4`, `rootfs/usr/share/brass/python/buttons.py:3`, `rootfs/usr/share/brass/python/clock.py:3`, `rootfs/usr/share/brass/python/info.py:3`, `rootfs/usr/share/brass/python/layout.py:2` … (20) |
| `lv_coord_t` | `lv_drivers/display/fbdev.c:193`, `lv_drivers/display/fbdev.c:201`, `lv_drivers/indev/libinput.c:390`, `lv_drivers/indev/libinput.c:391`, `src/dialog.c:32`, `src/dialog.c:33` … (102) |
| `lv_disp_drv_t` | `lv_drivers/display/fbdev.c:175`, `lv_drivers/display/fbdev.h:45`, `lv_drivers/indev/libinput.c:384`, `src/render/render.c:13`, `src/render/render.h:16` |
| `lv_disp_flush_ready` | `lv_drivers/display/fbdev.c:182`, `lv_drivers/display/fbdev.c:218` |
| `lv_disp_get_default` | `lv_drivers/indev/libinput.c:384` |
| `lv_disp_get_hor_res` | `src/render/draw_img_decoded.c:11` |
| `lv_disp_t` | `src/render/blend.c:53` |
| `lv_display_get_refr_timer` | `src/main.c:122` |
| `lv_display_t` | `src/main.c:104` |
| `lv_draw_buf_create` | `src/dialog_sstv.c:197`, `src/widgets/lv_waterfall.c:129` |
| `lv_draw_buf_destroy` | `src/dialog_sstv.c:146`, `src/widgets/lv_waterfall.c:118`, `src/widgets/lv_waterfall.c:312` |
| `lv_draw_buf_flush_cache` | `src/widgets/lv_waterfall.c:178`, `src/widgets/lv_waterfall.c:324` |
| `lv_draw_buf_t` | `src/dialog_sstv.c:50`, `src/widgets/lv_waterfall.c:22`, `src/widgets/lv_waterfall.c:200`, `src/widgets/lv_waterfall.c:238` |
| `lv_draw_ctx_t` | `src/render/render.c:13`, `src/render/render.h:16` |
| `lv_draw_img_dsc_t` | `src/render/draw_img_decoded.c:15`, `src/render/draw_img_decoded.c:18`, `src/render/draw_img_decoded.c:108`, `src/render/draw_img_decoded.h:16` |
| `lv_draw_label` | `src/dialog_ft8.c:822`, `src/dialog_ft8.c:830`, `src/dialog_swrscan.c:177`, `src/dialog_swrscan.c:207`, `src/widgets/lv_bandinfo.c:180`, `src/widgets/lv_xmeter.c:235` |
| `lv_draw_label_dsc_init` | `src/dialog_swrscan.c:142`, `src/pannel.c:98`, `src/widgets/lv_bandinfo.c:148`, `src/widgets/lv_xmeter.c:168` |
| `lv_draw_label_dsc_t` | `src/dialog_ft8.c:774`, `src/dialog_ft8.c:783`, `src/dialog_ft8.c:809`, `src/dialog_swrscan.c:141`, `src/pannel.c:96`, `src/widgets/lv_bandinfo.c:146` … (7) |
| `lv_draw_line` | `src/dialog_swrscan.c:165`, `src/dialog_swrscan.c:194`, `src/dialog_swrscan.c:226`, `src/widgets/lv_finder.c:291`, `src/widgets/lv_spectrum.c:335`, `src/widgets/lv_spectrum.c:354` … (7) |
| `lv_draw_line_dsc_init` | `src/dialog_swrscan.c:124`, `src/widgets/lv_finder.c:275`, `src/widgets/lv_spectrum.c:290`, `src/widgets/lv_spectrum.c:294`, `src/widgets/lv_spectrum3d.c:326` |
| `lv_draw_line_dsc_t` | `src/dialog_swrscan.c:121`, `src/widgets/lv_finder.c:273`, `src/widgets/lv_spectrum.c:285`, `src/widgets/lv_spectrum.c:286`, `src/widgets/lv_spectrum3d.c:321` |
| `lv_draw_mask_is_any` | `src/render/draw_img_decoded.c:26` |
| `lv_draw_mask_res_t` | `src/render/draw_img_decoded.c:80` |
| `lv_draw_rect` | `src/widgets/lv_bandinfo.c:166`, `src/widgets/lv_finder.c:268`, `src/widgets/lv_xmeter.c:208` |
| `lv_draw_rect_dsc_init` | `src/widgets/lv_bandinfo.c:149`, `src/widgets/lv_finder.c:265`, `src/widgets/lv_xmeter.c:193` |
| `lv_draw_rect_dsc_t` | `src/widgets/lv_bandinfo.c:144`, `src/widgets/lv_finder.c:263`, `src/widgets/lv_xmeter.c:164` |
| `lv_draw_sw` | `src/render/render.h:12` |
| `lv_draw_sw_blend` | `src/render/blend.h:12`, `src/render/draw_img_decoded.c:42`, `src/render/draw_img_decoded.c:94`, `src/render/draw_img_decoded.h:12` |
| `lv_draw_sw_blend_dsc_t` | `src/render/blend.c:34`, `src/render/blend.h:14`, `src/render/draw_img_decoded.c:29`, `src/render/draw_img_decoded.c:31` |
| `lv_draw_sw_ctx_t` | `src/render/render.h:14` |
| `lv_draw_sw_init_ctx` | `src/render/render.c:14` |
| `lv_draw_task_get_area` | `src/dialog_ft8.c:807` |
| `lv_draw_task_get_label_dsc` | `src/dialog_ft8.c:783` |
| `lv_draw_task_t` | `src/dialog_ft8.c:782` |
| `lv_drivers` | `lv_drivers/CMakeLists.txt:3`, `lv_drivers/CMakeLists.txt:11`, `lv_drivers/CMakeLists.txt:13`, `lv_drivers/CMakeLists.txt:16`, `lv_drivers/CMakeLists.txt:17`, `lv_drivers/CMakeLists.txt:19` … (16) |
| `lv_dropdown_add_option` | `src/dialog_audio_settings.c:111`, `src/dialog_settings.c:326`, `src/dialog_settings.c:394`, `src/dialog_settings.c:435` |
| `lv_dropdown_clear_options` | `src/dialog_settings.c:321`, `src/dialog_settings.c:389`, `src/dialog_settings.c:430` |
| `lv_dropdown_create` | `src/dialog.c:178` |
| `lv_dropdown_get_list` | `src/dialog.c:185` |
| `lv_dropdown_get_selected` | `src/dialog_audio_settings.c:66`, `src/dialog_audio_settings.c:366`, `src/dialog_audio_settings.c:402`, `src/dialog_rf_settings.c:46`, `src/dialog_settings.c:74`, `src/dialog_settings.c:271` … (8) |
| `lv_dropdown_set_options` | `src/dialog_audio_settings.c:121`, `src/dialog_audio_settings.c:386`, `src/dialog_audio_settings.c:426`, `src/dialog_audio_settings.c:436`, `src/dialog_rf_settings.c:60`, `src/dialog_settings.c:111` … (7) |
| `lv_dropdown_set_selected` | `src/dialog_audio_settings.c:74`, `src/dialog_audio_settings.c:83`, `src/dialog_audio_settings.c:147`, `src/dialog_audio_settings.c:387`, `src/dialog_audio_settings.c:427`, `src/dialog_audio_settings.c:437` … (11) |
| `lv_dropdown_set_symbol` | `src/dialog.c:181` |
| `lv_drv_conf` | `lv_drivers/CMakeLists.txt:42`, `lv_drivers/display/fbdev.h:18`, `lv_drivers/display/fbdev.h:20`, `lv_drivers/indev/evdev.h:18`, `lv_drivers/indev/evdev.h:20`, `lv_drivers/indev/keyboard.h:18` … (15) |
| `lv_event_cb_t` | `src/buttons.h:40`, `src/dialog.h:39`, `src/dialog_audio_settings.c:35` |
| `lv_event_code_t` | `src/brass_msg.h:21`, `src/dialog.c:82`, `src/dialog.h:48`, `src/queue.c:18`, `src/queue.c:73`, `src/queue.c:97` … (14) |
| `lv_event_dsc_t` | `src/buttons.c:41` |
| `lv_event_get_code` | `src/textarea_window.c:68`, `src/widgets/lv_bandinfo.c:104`, `src/widgets/lv_finder.c:235`, `src/widgets/lv_spectrum.c:278`, `src/widgets/lv_spectrum3d.c:315`, `src/widgets/lv_xmeter.c:158` |
| `lv_event_get_draw_task` | `src/dialog_ft8.c:782` |
| `lv_event_get_layer` | `src/dialog_swrscan.c:120`, `src/widgets/lv_bandinfo.c:115`, `src/widgets/lv_finder.c:240`, `src/widgets/lv_spectrum.c:283`, `src/widgets/lv_spectrum3d.c:320`, `src/widgets/lv_xmeter.c:163` |
| `lv_event_get_param` | `src/brass_msg.h:46`, `src/dialog.c:275`, `src/dialog_bluetooth.c:145`, `src/dialog_freq.c:91`, `src/dialog_ft8.c:735`, `src/dialog_gps.c:143` … (17) |
| `lv_event_get_target` | `src/dialog_audio_settings.c:64`, `src/dialog_audio_settings.c:160`, `src/dialog_audio_settings.c:168`, `src/dialog_audio_settings.c:272`, `src/dialog_audio_settings.c:340`, `src/dialog_audio_settings.c:364` … (32) |
| `lv_event_get_user_data` | `src/brass_msg.c:85`, `src/buttons.c:268`, `src/buttons.c:274`, `src/buttons.c:280`, `src/buttons.c:287`, `src/buttons.c:294` … (28) |
| `lv_event_register_id` | `src/events.c:35`, `src/events.c:36`, `src/events.c:37`, `src/events.c:38`, `src/events.c:39`, `src/events.c:40` … (17) |
| `lv_event_t` | `src/brass_msg.c:84`, `src/brass_msg.h:45`, `src/buttons.c:47`, `src/buttons.c:48`, `src/buttons.c:49`, `src/buttons.c:50` … (178) |
| `lv_finder` | `src/dialog_ft8.c:42`, `src/msgs.h:13`, `src/python/python_lv_finder.c:11`, `src/python/python_trx.c:18`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_finder.c:11` |
| `lv_finder_class` | `src/widgets/lv_finder.c:37`, `src/widgets/lv_finder.c:52`, `src/widgets/lv_finder.h:28` |
| `lv_finder_constructor` | `src/widgets/lv_finder.c:43`, `src/widgets/lv_finder.c:53`, `src/widgets/lv_finder.c:209` |
| `lv_finder_create` | `src/dialog_ft8.c:1150`, `src/python/python_lv_finder.c:23`, `src/widgets/lv_finder.c:63`, `src/widgets/lv_finder.h:34` |
| `lv_finder_event` | `src/widgets/lv_finder.c:44`, `src/widgets/lv_finder.c:55`, `src/widgets/lv_finder.c:228` |
| `lv_finder_set_center` | `src/python/python_trx.c:211`, `src/widgets/lv_finder.c:100`, `src/widgets/lv_finder.h:42` |
| `lv_finder_set_cursor` | `src/python/python_lv_finder.c:36`, `src/python/python_trx.c:219`, `src/python/python_trx.c:220`, `src/python/python_trx.c:221`, `src/widgets/lv_finder.c:122`, `src/widgets/lv_finder.h:45` |
| `lv_finder_set_cursor_num` | `src/python/python_trx.c:218`, `src/widgets/lv_finder.c:112`, `src/widgets/lv_finder.h:44` |
| `lv_finder_set_offsets` | `src/python/python_trx.c:197`, `src/widgets/lv_finder.c:145`, `src/widgets/lv_finder.h:47` |
| `lv_finder_set_range` | `src/dialog_ft8.c:1228`, `src/widgets/lv_finder.c:75`, `src/widgets/lv_finder.h:40` |
| `lv_finder_set_span` | `src/python/python_trx.c:204`, `src/widgets/lv_finder.c:88`, `src/widgets/lv_finder.h:41` |
| `lv_finder_set_value` | `src/dialog_ft8.c:1100`, `src/dialog_ft8.c:1157`, `src/python/python_trx.c:236`, `src/python/python_trx.c:251`, `src/widgets/lv_finder.c:156`, `src/widgets/lv_finder.h:48` |
| `lv_finder_set_width` | `src/dialog_ft8.c:1156`, `src/widgets/lv_finder.c:134`, `src/widgets/lv_finder.h:46` |
| `lv_finder_t` | `src/widgets/lv_finder.c:15`, `src/widgets/lv_finder.c:56`, `src/widgets/lv_finder.c:78`, `src/widgets/lv_finder.c:91`, `src/widgets/lv_finder.c:103`, `src/widgets/lv_finder.c:115` … (14) |
| `lv_font_conv` | `font/conv.sh:3` |
| `lv_font_montserrat_14` | `lv_conf.h:697` |
| `lv_font_t` | `src/python/python_lv.c:30` |
| `lv_free` | `src/dialog_ft8.c:423`, `src/dialog_ft8.c:434`, `src/python/python_lv_object.c:199`, `src/python/python_lv_object.c:253`, `src/widgets/lv_spectrum.c:267`, `src/widgets/lv_spectrum.c:268` … (15) |
| `lv_freetype_font_create` | `src/python/python_lv.c:30` |
| `lv_grad_dir_t` | `src/python/python_lv_grad.c:26`, `src/python/python_lv_style.c:49` |
| `lv_grad_dsc_t` | `src/python/python.c:96`, `src/python/python.c:102`, `src/python/python.h:19`, `src/python/python_lv_grad.c:94`, `src/python/python_lv_grad.h:17`, `src/python/python_lv_grad.h:22` … (12) |
| `lv_grad_stop_t` | `src/widgets/lv_spectrum3d.c:92`, `src/widgets/lv_spectrum3d.c:93`, `src/widgets/lv_waterfall.c:95`, `src/widgets/lv_waterfall.c:96` |
| `lv_group_add_obj` | `src/dialog.c:165`, `src/dialog_bluetooth.c:102`, `src/dialog_freq.c:82`, `src/dialog_ft8.c:1185`, `src/dialog_gps.c:193`, `src/dialog_msg_cw.c:100` … (17) |
| `lv_group_create` | `src/keyboard.c:250` |
| `lv_group_focus_obj` | `src/dialog_sstv.c:425`, `src/dialog_sstv.c:558`, `src/dialog_sstv.c:609` |
| `lv_group_get_editing` | `src/dialog.c:279`, `src/hkey.c:47` |
| `lv_group_get_focused` | `src/hkey.c:43`, `src/keypad.c:54`, `src/keypad.c:67` |
| `lv_group_remove_obj` | `src/dialog_msg_cw.c:234`, `src/dialog_msg_cw.c:242`, `src/dialog_msg_voice.c:766`, `src/dialog_recorder.c:318`, `src/main_screen.c:766` |
| `lv_group_set_editing` | `src/dialog.c:279`, `src/dialog_bluetooth.c:103`, `src/dialog_ft8.c:1186`, `src/dialog_msg_cw.c:101`, `src/dialog_msg_cw.c:138`, `src/dialog_msg_voice.c:398` … (11) |
| `lv_group_t` | `src/dialog.c:279`, `src/keyboard.c:40`, `src/keyboard.h:33` |
| `lv_hiding` | `src/python/python_lv_hiding.c:11`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_bandinfo.h:19`, `src/widgets/lv_hiding.c:11`, `src/widgets/lv_hiding_private.h:3` |
| `lv_hiding_class` | `src/widgets/lv_bandinfo.c:42`, `src/widgets/lv_hiding.c:18`, `src/widgets/lv_hiding.c:32`, `src/widgets/lv_hiding.h:26` |
| `lv_hiding_constructor` | `src/widgets/lv_hiding.c:24`, `src/widgets/lv_hiding.c:33`, `src/widgets/lv_hiding.c:104` |
| `lv_hiding_create` | `src/python/python_lv_hiding.c:23`, `src/widgets/lv_hiding.c:43`, `src/widgets/lv_hiding.h:32` |
| `lv_hiding_destructor` | `src/widgets/lv_hiding.c:25`, `src/widgets/lv_hiding.c:34`, `src/widgets/lv_hiding.c:123` |
| `lv_hiding_private` | `src/widgets/lv_bandinfo.c:13`, `src/widgets/lv_hiding.c:12` |
| `lv_hiding_set_timeout` | `src/python/python_lv_hiding.c:33`, `src/widgets/lv_hiding.c:55`, `src/widgets/lv_hiding.h:38` |
| `lv_hiding_t` | `src/widgets/lv_bandinfo.c:19`, `src/widgets/lv_hiding.c:36`, `src/widgets/lv_hiding.c:58`, `src/widgets/lv_hiding.c:66`, `src/widgets/lv_hiding.c:87`, `src/widgets/lv_hiding.c:99` … (10) |
| `lv_hiding_touch` | `src/python/python_lv_hiding.c:41`, `src/widgets/lv_bandinfo.c:69`, `src/widgets/lv_bandinfo.c:78`, `src/widgets/lv_hiding.c:63`, `src/widgets/lv_hiding.h:39` |
| `lv_image_cache` | `src/dialog_sstv.c:23`, `src/widgets/lv_waterfall.c:16` |
| `lv_image_cache_drop` | `src/dialog_sstv.c:145`, `src/dialog_sstv.c:207`, `src/dialog_sstv.c:452`, `src/widgets/lv_waterfall.c:117`, `src/widgets/lv_waterfall.c:140`, `src/widgets/lv_waterfall.c:311` |
| `lv_image_create` | `src/dialog_sstv.c:194`, `src/widgets/lv_waterfall.c:136` |
| `lv_image_set_inner_align` | `src/dialog_sstv.c:227` |
| `lv_image_set_src` | `src/dialog_sstv.c:206`, `src/dialog_sstv.c:212`, `src/widgets/lv_waterfall.c:138` |
| `lv_img_cf_t` | `src/render/draw_img_decoded.c:15`, `src/render/draw_img_decoded.c:20`, `src/render/draw_img_decoded.c:108`, `src/render/draw_img_decoded.h:18` |
| `lv_img_dsc_t` | `src/screenshot.c:23` |
| `lv_indev_add_event_cb` | `src/keyboard.c:214` |
| `lv_indev_create` | `src/encoder.c:57`, `src/keyboard.c:192`, `src/keypad.c:177`, `src/rotary.c:68` |
| `lv_indev_data_t` | `lv_drivers/indev/evdev.c:117`, `lv_drivers/indev/evdev.h:59`, `lv_drivers/indev/keyboard.h:65`, `lv_drivers/indev/libinput.c:204`, `lv_drivers/indev/libinput.c:216`, `lv_drivers/indev/libinput_drv.h:125` … (13) |
| `lv_indev_delete` | `src/keyboard.c:48`, `src/keyboard.c:228` |
| `lv_indev_drv_t` | `lv_drivers/indev/evdev.c:117`, `lv_drivers/indev/evdev.h:59`, `lv_drivers/indev/keyboard.h:65`, `lv_drivers/indev/libinput.c:204`, `lv_drivers/indev/libinput.c:216`, `lv_drivers/indev/libinput_drv.h:125` … (9) |
| `lv_indev_get_user_data` | `src/encoder.c:22`, `src/keyboard.c:83`, `src/keypad.c:34`, `src/rotary.c:23` |
| `lv_indev_set_group` | `src/encoder.c:62`, `src/keyboard.c:213`, `src/keypad.c:183`, `src/rotary.c:73` |
| `lv_indev_set_long_press_time` | `src/keypad.c:181` |
| `lv_indev_set_read_cb` | `src/encoder.c:59`, `src/keyboard.c:211`, `src/keypad.c:179`, `src/rotary.c:70` |
| `lv_indev_set_type` | `src/encoder.c:58`, `src/keyboard.c:210`, `src/keypad.c:178`, `src/rotary.c:69` |
| `lv_indev_set_user_data` | `src/encoder.c:60`, `src/keyboard.c:212`, `src/keypad.c:180`, `src/rotary.c:71` |
| `lv_indev_state_t` | `src/keyboard.c:33` |
| `lv_indev_t` | `src/encoder.c:20`, `src/encoder.h:19`, `src/keyboard.c:29`, `src/keyboard.c:82`, `src/keyboard.c:192`, `src/keypad.c:32` … (9) |
| `lv_init` | `src/main.c:101` |
| `lv_keyboard_create` | `src/textarea_window.c:127` |
| `lv_keyboard_set_mode` | `src/textarea_window.c:130` |
| `lv_keyboard_set_textarea` | `src/textarea_window.c:129` |
| `lv_label_create` | `src/buttons.c:212`, `src/dialog.c:235`, `src/dialog.c:255`, `src/dialog_gps.c:199`, `src/dialog_gps.c:205`, `src/dialog_gps.c:215` … (15) |
| `lv_label_set_text` | `src/buttons.c:241`, `src/buttons.c:262`, `src/dialog.c:238`, `src/dialog.c:258`, `src/dialog_gps.c:148`, `src/dialog_gps.c:152` … (25) |
| `lv_label_set_text_static` | `src/pannel.c:111`, `src/pannel.c:163` |
| `lv_layer_t` | `src/dialog_swrscan.c:120`, `src/widgets/lv_bandinfo.c:115`, `src/widgets/lv_finder.c:240`, `src/widgets/lv_spectrum.c:283`, `src/widgets/lv_spectrum3d.c:320`, `src/widgets/lv_xmeter.c:163` |
| `lv_lgfx_user` | `lv_conf.h:1368` |
| `lv_libpng_init` | `src/main.c:102` |
| `lv_linux_fbdev` | `src/main.c:10` |
| `lv_linux_fbdev_create` | `src/main.c:104` |
| `lv_linux_fbdev_set_file` | `src/main.c:105` |
| `lv_load_font` | `src/python/python_lv.c:23`, `src/python/python_lv.c:41` |
| `lv_log_level_t` | `src/main.c:66` |
| `lv_log_stderr_cb` | `src/main.c:66` |
| `lv_malloc` | `src/dialog_ft8.c:347`, `src/dialog_ft8.c:392`, `src/dialog_ft8.c:413`, `src/python/python_lv_object.c:240`, `src/widgets/lv_spectrum3d.c:111`, `src/widgets/lv_spectrum3d.c:112` … (7) |
| `lv_mem_buf_get` | `src/render/draw_img_decoded.c:69`, `src/render/draw_img_decoded.c:70` |
| `lv_mem_buf_release` | `src/render/draw_img_decoded.c:102`, `src/render/draw_img_decoded.c:103` |
| `lv_memset_00` | `src/render/draw_img_decoded.c:31` |
| `lv_methods` | `src/python/python_lv.c:40`, `src/python/python_lv.c:50` |
| `lv_module` | `src/python/python_lv.c:45`, `src/python/python_lv.c:67` |
| `lv_obj_add_event_cb` | `src/brass_msg.c:95`, `src/brass_msg.c:106`, `src/buttons.c:239`, `src/dialog.c:168`, `src/dialog_audio_settings.c:154`, `src/dialog_audio_settings.c:228` … (83) |
| `lv_obj_add_flag` | `src/buttons.c:446`, `src/dialog.c:163`, `src/dialog_ft8.c:1182`, `src/dialog_sstv.c:191`, `src/python/python_lv_object.c:309` |
| `lv_obj_add_state` | `src/dialog_audio_settings.c:131`, `src/dialog_audio_settings.c:141`, `src/dialog_audio_settings.c:151`, `src/dialog_settings.c:86` |
| `lv_obj_add_style` | `src/dialog.c:126`, `src/dialog.c:129`, `src/dialog.c:143`, `src/dialog.c:158`, `src/dialog.c:159`, `src/dialog.c:160` … (43) |
| `lv_obj_align` | `src/widgets/lv_waterfall.c:139`, `src/widgets/lv_waterfall.c:325` |
| `lv_obj_center` | `src/buttons.c:214`, `src/dialog.c:183`, `src/dialog.c:199`, `src/dialog.c:216`, `src/dialog_bluetooth.c:93`, `src/dialog_msg_cw.c:103` … (10) |
| `lv_obj_class` | `src/widgets/lv_finder.c:54`, `src/widgets/lv_hiding.c:35`, `src/widgets/lv_spectrum.c:54`, `src/widgets/lv_spectrum3d.c:54`, `src/widgets/lv_waterfall.c:57`, `src/widgets/lv_xmeter.c:51` |
| `lv_obj_class_create_obj` | `src/widgets/lv_bandinfo.c:53`, `src/widgets/lv_finder.c:65`, `src/widgets/lv_hiding.c:45`, `src/widgets/lv_spectrum.c:64`, `src/widgets/lv_spectrum3d.c:64`, `src/widgets/lv_waterfall.c:67` … (7) |
| `lv_obj_class_init_obj` | `src/widgets/lv_bandinfo.c:54`, `src/widgets/lv_finder.c:66`, `src/widgets/lv_hiding.c:46`, `src/widgets/lv_spectrum.c:65`, `src/widgets/lv_spectrum3d.c:65`, `src/widgets/lv_waterfall.c:68` … (7) |
| `lv_obj_class_private` | `src/widgets/lv_bandinfo.c:14`, `src/widgets/lv_finder.c:12`, `src/widgets/lv_hiding.c:13`, `src/widgets/lv_spectrum.c:13`, `src/widgets/lv_spectrum3d.c:14`, `src/widgets/lv_waterfall.c:14` … (7) |
| `lv_obj_class_t` | `src/widgets/lv_bandinfo.c:33`, `src/widgets/lv_bandinfo.c:34`, `src/widgets/lv_bandinfo.c:40`, `src/widgets/lv_bandinfo.c:85`, `src/widgets/lv_bandinfo.c:97`, `src/widgets/lv_bandinfo.h:31` … (46) |
| `lv_obj_clear_flag` | `src/buttons.c:444`, `src/dialog.c:132`, `src/dialog_ft8.c:1141`, `src/dialog_settings.c:530`, `src/python/python_lv_object.c:296`, `src/textarea_window.c:109` … (7) |
| `lv_obj_create` | `src/dialog.c:123`, `src/dialog.c:141`, `src/dialog_sstv.c:177`, `src/dialog_sstv.c:587`, `src/dialog_swrscan.c:240`, `src/python/python_lv_object.c:86` … (7) |
| `lv_obj_del` | `src/dialog.c:70`, `src/textarea_window.c:153`, `src/textarea_window.c:158` |
| `lv_obj_delete` | `src/dialog_ft8.c:857`, `src/dialog_ft8.c:860`, `src/dialog_sstv.c:200`, `src/dialog_sstv.c:417`, `src/dialog_sstv.c:478`, `src/dialog_sstv.c:552` … (9) |
| `lv_obj_event_base` | `src/widgets/lv_bandinfo.c:100`, `src/widgets/lv_finder.c:231`, `src/widgets/lv_spectrum.c:274`, `src/widgets/lv_spectrum3d.c:311`, `src/widgets/lv_xmeter.c:154` |
| `lv_obj_flag_t` | `src/python/python_lv_object.c:293`, `src/python/python_lv_object.c:306` |
| `lv_obj_get_coords` | `src/dialog_swrscan.c:127`, `src/widgets/lv_bandinfo.c:118`, `src/widgets/lv_finder.c:244`, `src/widgets/lv_spectrum.c:299`, `src/widgets/lv_spectrum3d.c:331`, `src/widgets/lv_xmeter.c:174` |
| `lv_obj_get_height` | `src/dialog_swrscan.c:133`, `src/widgets/lv_bandinfo.c:122`, `src/widgets/lv_finder.c:177`, `src/widgets/lv_finder.c:248`, `src/widgets/lv_spectrum.c:304`, `src/widgets/lv_spectrum3d.c:336` … (8) |
| `lv_obj_get_style_border_width` | `src/widgets/lv_finder.c:178`, `src/widgets/lv_finder.c:249` |
| `lv_obj_get_style_opa` | `src/widgets/lv_hiding.c:70`, `src/widgets/lv_hiding.c:89` |
| `lv_obj_get_style_opa_layered` | `src/dialog_ft8.c:1074`, `src/dialog_ft8.c:1104`, `src/pannel.c:36`, `src/pannel.c:177` |
| `lv_obj_get_style_pad_column` | `src/widgets/lv_xmeter.c:171` |
| `lv_obj_get_style_pad_left` | `src/widgets/lv_finder.c:256` |
| `lv_obj_get_style_pad_right` | `src/widgets/lv_finder.c:258` |
| `lv_obj_get_style_text_align` | `src/dialog_ft8.c:777` |
| `lv_obj_get_style_text_color` | `src/dialog_ft8.c:776` |
| `lv_obj_get_style_text_font` | `src/dialog_ft8.c:775` |
| `lv_obj_get_style_width` | `src/widgets/lv_xmeter.c:170` |
| `lv_obj_get_user_data` | `src/buttons.c:231`, `src/buttons.c:256` |
| `lv_obj_get_width` | `src/dialog_ft8.c:1146`, `src/dialog_ft8.c:1176`, `src/dialog_swrscan.c:132`, `src/pannel.c:104`, `src/widgets/lv_bandinfo.c:121`, `src/widgets/lv_finder.c:176` … (13) |
| `lv_obj_has_state` | `src/dialog_settings.c:60` |
| `lv_obj_init_draw_label_dsc` | `src/pannel.c:99`, `src/widgets/lv_bandinfo.c:153`, `src/widgets/lv_bandinfo.c:156`, `src/widgets/lv_xmeter.c:216` |
| `lv_obj_init_draw_line_dsc` | `src/widgets/lv_finder.c:276`, `src/widgets/lv_spectrum.c:291`, `src/widgets/lv_spectrum.c:295` |
| `lv_obj_init_draw_rect_dsc` | `src/widgets/lv_bandinfo.c:152`, `src/widgets/lv_bandinfo.c:155`, `src/widgets/lv_finder.c:266`, `src/widgets/lv_xmeter.c:197`, `src/widgets/lv_xmeter.c:199`, `src/widgets/lv_xmeter.c:201` … (7) |
| `lv_obj_invalidate` | `src/dialog_sstv.c:453`, `src/dialog_swrscan.c:91`, `src/dialog_swrscan.c:232`, `src/dialog_swrscan.c:274`, `src/dialog_swrscan.c:301`, `src/python/python_trx.c:56` … (23) |
| `lv_obj_invalidate_area` | `src/widgets/lv_finder.c:203` |
| `lv_obj_is_valid` | `src/queue.c:45`, `src/queue.c:57` |
| `lv_obj_move_foreground` | `src/python/python_lv_object.c:381` |
| `lv_obj_move_to_index` | `src/dialog_sstv.c:231` |
| `lv_obj_private` | `src/widgets/lv_finder.c:13`, `src/widgets/lv_hiding_private.h:4`, `src/widgets/lv_spectrum.c:14`, `src/widgets/lv_spectrum3d.c:15`, `src/widgets/lv_waterfall.c:15`, `src/widgets/lv_xmeter.c:15` |
| `lv_obj_remove_event_dsc` | `src/buttons.c:234`, `src/buttons.c:259` |
| `lv_obj_remove_style` | `src/dialog_msg_cw.c:79` |
| `lv_obj_remove_style_all` | `src/dialog.c:125`, `src/dialog.c:156`, `src/dialog.c:187`, `src/dialog_bluetooth.c:90`, `src/dialog_ft8.c:1139`, `src/dialog_ft8.c:1152` … (13) |
| `lv_obj_scroll_to_view` | `src/dialog_sstv.c:127` |
| `lv_obj_send_event` | `src/brass_msg.c:81`, `src/buttons.c:357`, `src/buttons.c:358`, `src/dialog.c:84`, `src/dialog_bluetooth.c:175`, `src/dialog_ft8.c:766` … (16) |
| `lv_obj_set_flex_align` | `src/dialog_sstv.c:187`, `src/dialog_sstv.c:598` |
| `lv_obj_set_flex_flow` | `src/dialog_sstv.c:186`, `src/dialog_sstv.c:597` |
| `lv_obj_set_grid_cell` | `src/dialog.c:172`, `src/dialog.c:239`, `src/dialog.c:259` |
| `lv_obj_set_grid_dsc_array` | `src/dialog.c:49`, `src/dialog.c:148` |
| `lv_obj_set_height` | `src/dialog_sstv.c:180` |
| `lv_obj_set_layout` | `src/dialog.c:149` |
| `lv_obj_set_pos` | `src/dialog_gps.c:203`, `src/dialog_gps.c:209`, `src/dialog_gps.c:219`, `src/dialog_gps.c:225`, `src/dialog_gps.c:235`, `src/dialog_gps.c:241` … (12) |
| `lv_obj_set_scroll_dir` | `src/dialog_sstv.c:599` |
| `lv_obj_set_size` | `src/dialog.c:171`, `src/dialog_bluetooth.c:92`, `src/dialog_gps.c:202`, `src/dialog_gps.c:208`, `src/dialog_gps.c:218`, `src/dialog_gps.c:224` … (19) |
| `lv_obj_set_style_bg_color` | `src/dialog_msg_cw.c:96`, `src/dialog_sstv.c:182` |
| `lv_obj_set_style_bg_opa` | `src/dialog_msg_cw.c:88`, `src/dialog_msg_cw.c:97`, `src/dialog_sstv.c:183`, `src/dialog_sstv.c:595`, `src/dialog_swrscan.c:249` |
| `lv_obj_set_style_border_color` | `src/dialog_sstv.c:119`, `src/dialog_sstv.c:126`, `src/dialog_sstv.c:185` |
| `lv_obj_set_style_border_width` | `src/dialog_msg_cw.c:86`, `src/dialog_sstv.c:118`, `src/dialog_sstv.c:125`, `src/dialog_sstv.c:184`, `src/dialog_sstv.c:596`, `src/dialog_swrscan.c:250` |
| `lv_obj_set_style_line_color` | `src/python/python_lv_object.c:359` |
| `lv_obj_set_style_line_width` | `src/python/python_lv_object.c:345` |
| `lv_obj_set_style_opa` | `src/python/python_lv_object.c:373`, `src/widgets/lv_hiding.c:95` |
| `lv_obj_set_style_opa_layered` | `src/dialog_ft8.c:1080`, `src/pannel.c:44`, `src/pannel.c:123`, `src/pannel.c:164`, `src/pannel.c:166` |
| `lv_obj_set_style_pad_all` | `src/dialog_sstv.c:181`, `src/dialog_sstv.c:592` |
| `lv_obj_set_style_pad_bottom` | `src/dialog_msg_cw.c:91` |
| `lv_obj_set_style_pad_column` | `src/dialog_sstv.c:594` |
| `lv_obj_set_style_pad_left` | `src/dialog_msg_cw.c:92` |
| `lv_obj_set_style_pad_right` | `src/dialog_msg_cw.c:93` |
| `lv_obj_set_style_pad_row` | `src/dialog_sstv.c:593` |
| `lv_obj_set_style_pad_top` | `src/dialog_msg_cw.c:90` |
| `lv_obj_set_style_text_align` | `src/buttons.c:216` |
| `lv_obj_set_style_text_color` | `src/dialog_msg_cw.c:89`, `src/dialog_msg_cw.c:95` |
| `lv_obj_set_user_data` | `src/buttons.c:215` |
| `lv_obj_set_width` | `src/dialog_sstv.c:179` |
| `lv_obj_t` | `src/brass_msg.c:88`, `src/brass_msg.c:101`, `src/brass_msg.h:29`, `src/brass_msg.h:30`, `src/buttons.c:39`, `src/buttons.c:210` … (352) |
| `lv_obj_update_layout` | `src/dialog_ft8.c:1145`, `src/dialog_ft8.c:1173`, `src/widgets/lv_spectrum3d.c:107`, `src/widgets/lv_waterfall.c:107` |
| `lv_opa_t` | `src/python/python_lv_object.c:369`, `src/python/python_lv_style.c:45`, `src/python/python_lv_style.c:47`, `src/python/python_lv_style.c:68`, `src/python/python_lv_style.c:147`, `src/render/blend.c:25` … (20) |
| `lv_os_get_idle_percent` | `lv_conf.h:1102` |
| `lv_os_get_proc_idle_percent` | `lv_conf.h:1108` |
| `lv_part_t` | `src/python/python_lv_object.c:274` |
| `lv_path` | `src/dialog_sstv.c:209`, `src/dialog_sstv.c:211`, `src/dialog_sstv.c:212` |
| `lv_point_t` | `lv_drivers/indev/libinput_drv.h:58`, `src/dialog_swrscan.c:135`, `src/dialog_swrscan.c:149`, `src/pannel.c:85`, `src/pannel.c:86`, `src/widgets/lv_bandinfo.c:170` … (11) |
| `lv_profiler_builtin` | `lv_conf.h:1143` |
| `lv_realloc` | `src/widgets/lv_spectrum.c:80`, `src/widgets/lv_spectrum.c:81` |
| `lv_res_t` | `src/widgets/lv_bandinfo.c:100`, `src/widgets/lv_finder.c:231`, `src/widgets/lv_spectrum.c:274`, `src/widgets/lv_spectrum3d.c:311`, `src/widgets/lv_xmeter.c:154` |
| `lv_scr_act` | `src/hkey.c:76`, `src/keypad.c:28`, `src/keypad.c:142`, `src/keypad.c:149`, `src/keypad.c:152`, `src/rotary.c:41` … (9) |
| `lv_scr_load` | `src/main.c:168` |
| `lv_slider_create` | `src/dialog.c:196` |
| `lv_slider_set_mode` | `src/dialog_settings.c:532` |
| `lv_slider_set_range` | `src/dialog_settings.c:536` |
| `lv_snapshot_take_to_buf` | `src/screenshot.c:105` |
| `lv_spectrum` | `src/python/python_lv_spectrum.c:11`, `src/python/python_trx.c:15`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_spectrum.c:12` |
| `lv_spectrum3d` | `src/python/python_lv_spectrum3d.c:12`, `src/python/python_trx.c:16`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_spectrum3d.c:13` |
| `lv_spectrum3d_add_data` | `src/python/python_trx.c:107`, `src/widgets/lv_spectrum3d.c:205`, `src/widgets/lv_spectrum3d.h:41` |
| `lv_spectrum3d_class` | `src/widgets/lv_spectrum3d.c:20`, `src/widgets/lv_spectrum3d.c:50`, `src/widgets/lv_spectrum3d.h:20` |
| `lv_spectrum3d_clear_data` | `src/python/python_lv_spectrum3d.c:60`, `src/python/python_trx.c:94`, `src/widgets/lv_spectrum3d.c:131`, `src/widgets/lv_spectrum3d.c:134`, `src/widgets/lv_spectrum3d.h:39` |
| `lv_spectrum3d_constructor` | `src/widgets/lv_spectrum3d.c:42`, `src/widgets/lv_spectrum3d.c:51`, `src/widgets/lv_spectrum3d.c:278` |
| `lv_spectrum3d_create` | `src/python/python_lv_spectrum3d.c:24`, `src/widgets/lv_spectrum3d.c:62`, `src/widgets/lv_spectrum3d.h:26` |
| `lv_spectrum3d_destructor` | `src/widgets/lv_spectrum3d.c:43`, `src/widgets/lv_spectrum3d.c:52`, `src/widgets/lv_spectrum3d.c:299` |
| `lv_spectrum3d_event` | `src/widgets/lv_spectrum3d.c:44`, `src/widgets/lv_spectrum3d.c:53`, `src/widgets/lv_spectrum3d.c:308` |
| `lv_spectrum3d_scroll_data` | `src/python/python_trx.c:87`, `src/widgets/lv_spectrum3d.c:145`, `src/widgets/lv_spectrum3d.h:40` |
| `lv_spectrum3d_set_data_size` | `src/python/python_lv_spectrum3d.c:37`, `src/widgets/lv_spectrum3d.c:101`, `src/widgets/lv_spectrum3d.h:34` |
| `lv_spectrum3d_set_grad` | `src/python/python_lv_spectrum3d.c:50`, `src/widgets/lv_spectrum3d.c:74`, `src/widgets/lv_spectrum3d.h:32` |
| `lv_spectrum3d_set_max` | `src/python/python_trx.c:101`, `src/widgets/lv_spectrum3d.c:258`, `src/widgets/lv_spectrum3d.h:35` |
| `lv_spectrum3d_set_min` | `src/python/python_trx.c:100`, `src/widgets/lv_spectrum3d.c:266`, `src/widgets/lv_spectrum3d.h:36` |
| `lv_spectrum3d_set_span` | `src/python/python_trx.c:93`, `src/widgets/lv_spectrum3d.c:250`, `src/widgets/lv_spectrum3d.h:37` |
| `lv_spectrum3d_t` | `src/widgets/lv_spectrum3d.c:36`, `src/widgets/lv_spectrum3d.c:55`, `src/widgets/lv_spectrum3d.c:77`, `src/widgets/lv_spectrum3d.c:104`, `src/widgets/lv_spectrum3d.c:137`, `src/widgets/lv_spectrum3d.c:148` … (13) |
| `lv_spectrum_add_data` | `src/python/python_trx.c:55`, `src/widgets/lv_spectrum.c:156`, `src/widgets/lv_spectrum.h:50` |
| `lv_spectrum_class` | `src/widgets/lv_spectrum.c:36`, `src/widgets/lv_spectrum.c:50`, `src/widgets/lv_spectrum.h:35` |
| `lv_spectrum_clear_data` | `src/python/python_lv_spectrum.c:45`, `src/python/python_trx.c:42`, `src/widgets/lv_spectrum.c:84`, `src/widgets/lv_spectrum.h:48` |
| `lv_spectrum_constructor` | `src/widgets/lv_spectrum.c:42`, `src/widgets/lv_spectrum.c:51`, `src/widgets/lv_spectrum.c:244` |
| `lv_spectrum_create` | `src/python/python_lv_spectrum.c:23`, `src/widgets/lv_spectrum.c:62`, `src/widgets/lv_spectrum.h:41` |
| `lv_spectrum_destructor` | `src/widgets/lv_spectrum.c:43`, `src/widgets/lv_spectrum.c:52`, `src/widgets/lv_spectrum.c:263` |
| `lv_spectrum_event` | `src/widgets/lv_spectrum.c:44`, `src/widgets/lv_spectrum.c:53`, `src/widgets/lv_spectrum.c:271` |
| `lv_spectrum_peak_t` | `src/widgets/lv_spectrum.c:30`, `src/widgets/lv_spectrum.c:81`, `src/widgets/lv_spectrum.c:103`, `src/widgets/lv_spectrum.c:170`, `src/widgets/lv_spectrum.h:27` |
| `lv_spectrum_scroll_data` | `src/python/python_trx.c:35`, `src/widgets/lv_spectrum.c:99`, `src/widgets/lv_spectrum.h:49` |
| `lv_spectrum_set_data_size` | `src/python/python_lv_spectrum.c:35`, `src/widgets/lv_spectrum.c:74`, `src/widgets/lv_spectrum.h:47` |
| `lv_spectrum_set_filled` | `src/widgets/lv_spectrum.c:208`, `src/widgets/lv_spectrum.h:54` |
| `lv_spectrum_set_max` | `src/python/python_trx.c:49`, `src/widgets/lv_spectrum.c:192`, `src/widgets/lv_spectrum.h:52` |
| `lv_spectrum_set_min` | `src/python/python_trx.c:48`, `src/widgets/lv_spectrum.c:200`, `src/widgets/lv_spectrum.h:53` |
| `lv_spectrum_set_peak` | `src/python/python_lv_spectrum.c:57`, `src/widgets/lv_spectrum.c:216`, `src/widgets/lv_spectrum.h:55` |
| `lv_spectrum_set_peak_hold` | `src/python/python_lv_spectrum.c:70`, `src/widgets/lv_spectrum.c:224`, `src/widgets/lv_spectrum.h:56` |
| `lv_spectrum_set_peak_speed` | `src/python/python_lv_spectrum.c:83`, `src/widgets/lv_spectrum.c:232`, `src/widgets/lv_spectrum.h:57` |
| `lv_spectrum_set_span` | `src/python/python_trx.c:41`, `src/widgets/lv_spectrum.c:184`, `src/widgets/lv_spectrum.h:51` |
| `lv_spectrum_t` | `src/widgets/lv_spectrum.c:16`, `src/widgets/lv_spectrum.c:55`, `src/widgets/lv_spectrum.c:77`, `src/widgets/lv_spectrum.c:87`, `src/widgets/lv_spectrum.c:102`, `src/widgets/lv_spectrum.c:159` … (17) |
| `lv_spinbox_create` | `src/dialog_audio_settings.c:194`, `src/dialog_audio_settings.c:219`, `src/dialog_audio_settings.c:232`, `src/dialog_audio_settings.c:248`, `src/dialog_audio_settings.c:258`, `src/dialog_audio_settings.c:299` … (26) |
| `lv_spinbox_get_value` | `src/dialog_audio_settings.c:163`, `src/dialog_audio_settings.c:172`, `src/dialog_audio_settings.c:276`, `src/dialog_audio_settings.c:343`, `src/dialog_audio_settings.c:411`, `src/dialog_rf_settings.c:72` … (16) |
| `lv_spinbox_set_digit_format` | `src/dialog_audio_settings.c:203`, `src/dialog_audio_settings.c:207`, `src/dialog_audio_settings.c:211`, `src/dialog_audio_settings.c:225`, `src/dialog_audio_settings.c:238`, `src/dialog_audio_settings.c:253` … (30) |
| `lv_spinbox_set_digit_step_direction` | `src/dialog_audio_settings.c:215`, `src/dialog_audio_settings.c:226`, `src/dialog_audio_settings.c:239`, `src/dialog_audio_settings.c:255`, `src/dialog_audio_settings.c:265`, `src/dialog_audio_settings.c:306` … (28) |
| `lv_spinbox_set_range` | `src/dialog_audio_settings.c:202`, `src/dialog_audio_settings.c:206`, `src/dialog_audio_settings.c:210`, `src/dialog_audio_settings.c:224`, `src/dialog_audio_settings.c:237`, `src/dialog_audio_settings.c:252` … (28) |
| `lv_spinbox_set_value` | `src/dialog_audio_settings.c:178`, `src/dialog_audio_settings.c:198`, `src/dialog_audio_settings.c:223`, `src/dialog_audio_settings.c:236`, `src/dialog_audio_settings.c:254`, `src/dialog_audio_settings.c:264` … (24) |
| `lv_style_init` | `src/python/python_lv_style.c:22` |
| `lv_style_selector_t` | `src/dialog_ft8.c:774`, `src/python/python_lv_object.c:342`, `src/python/python_lv_object.c:356`, `src/python/python_lv_object.c:370` |
| `lv_style_set_bg_color` | `src/python/python_lv_style.c:44` |
| `lv_style_set_bg_grad` | `src/python/python_lv_style.c:52` |
| `lv_style_set_bg_grad_color` | `src/python/python_lv_style.c:48` |
| `lv_style_set_bg_grad_dir` | `src/python/python_lv_style.c:49` |
| `lv_style_set_bg_grad_stop` | `src/python/python_lv_style.c:51` |
| `lv_style_set_bg_image_opa` | `src/python/python_lv_style.c:47` |
| `lv_style_set_bg_image_src` | `src/python/python_lv_style.c:46` |
| `lv_style_set_bg_main_stop` | `src/python/python_lv_style.c:50` |
| `lv_style_set_bg_opa` | `src/python/python_lv_style.c:45` |
| `lv_style_set_border_color` | `src/python/python_lv_style.c:67` |
| `lv_style_set_border_opa` | `src/python/python_lv_style.c:68` |
| `lv_style_set_border_width` | `src/python/python_lv_style.c:69` |
| `lv_style_set_height` | `src/python/python_lv_style.c:100` |
| `lv_style_set_line_color` | `src/python/python_lv_style.c:146` |
| `lv_style_set_line_opa` | `src/python/python_lv_style.c:147` |
| `lv_style_set_line_width` | `src/python/python_lv_style.c:145` |
| `lv_style_set_max_height` | `src/python/python_lv_style.c:179` |
| `lv_style_set_max_width` | `src/python/python_lv_style.c:178` |
| `lv_style_set_pad_all` | `src/python/python_lv_style.c:121` |
| `lv_style_set_pad_bottom` | `src/python/python_lv_style.c:127` |
| `lv_style_set_pad_column` | `src/python/python_lv_style.c:128` |
| `lv_style_set_pad_hor` | `src/python/python_lv_style.c:122` |
| `lv_style_set_pad_left` | `src/python/python_lv_style.c:124` |
| `lv_style_set_pad_right` | `src/python/python_lv_style.c:125` |
| `lv_style_set_pad_row` | `src/python/python_lv_style.c:129` |
| `lv_style_set_pad_top` | `src/python/python_lv_style.c:126` |
| `lv_style_set_pad_ver` | `src/python/python_lv_style.c:123` |
| `lv_style_set_radius` | `src/python/python_lv_style.c:80` |
| `lv_style_set_text_align` | `src/python/python_lv_style.c:163` |
| `lv_style_set_text_color` | `src/python/python_lv_style.c:162` |
| `lv_style_set_text_font` | `src/python/python_lv_style.c:164` |
| `lv_style_set_width` | `src/python/python_lv_style.c:99` |
| `lv_style_set_x` | `src/python/python_lv_style.c:97` |
| `lv_style_set_y` | `src/python/python_lv_style.c:98` |
| `lv_style_t` | `src/python/python.c:77`, `src/python/python.c:83`, `src/python/python.h:18`, `src/python/python_lv_style.c:210`, `src/python/python_lv_style.h:17`, `src/python/python_lv_style.h:22` … (79) |
| `lv_switch_create` | `src/dialog.c:213` |
| `lv_table_create` | `src/dialog_bluetooth.c:88`, `src/dialog_ft8.c:1161`, `src/dialog_msg_cw.c:77`, `src/dialog_msg_voice.c:489`, `src/dialog_recorder.c:254` |
| `lv_table_get_cell_user_data` | `src/dialog_bluetooth.c:69`, `src/dialog_bluetooth.c:151`, `src/dialog_bluetooth.c:197`, `src/dialog_bluetooth.c:214`, `src/dialog_bluetooth.c:226`, `src/dialog_ft8.c:432` … (8) |
| `lv_table_get_cell_value` | `src/dialog_bluetooth.c:225`, `src/dialog_ft8.c:746`, `src/dialog_ft8.c:1327`, `src/dialog_msg_cw.c:171`, `src/dialog_msg_voice.c:190`, `src/dialog_recorder.c:144` |
| `lv_table_get_col_cnt` | `src/dialog_ft8.c:788` |
| `lv_table_get_row_cnt` | `src/dialog_ft8.c:788` |
| `lv_table_get_row_count` | `src/dialog_bluetooth.c:67`, `src/dialog_ft8.c:430` |
| `lv_table_get_selected_cell` | `src/dialog_bluetooth.c:165`, `src/dialog_bluetooth.c:195`, `src/dialog_bluetooth.c:211`, `src/dialog_ft8.c:740`, `src/dialog_ft8.c:839`, `src/dialog_ft8.c:1320` … (11) |
| `lv_table_set_cell_user_data` | `src/dialog_bluetooth.c:70`, `src/dialog_bluetooth.c:169`, `src/dialog_bluetooth.c:229`, `src/dialog_bluetooth.c:236`, `src/dialog_bluetooth.c:240`, `src/dialog_ft8.c:435` … (7) |
| `lv_table_set_cell_value` | `src/dialog_bluetooth.c:107`, `src/dialog_bluetooth.c:112`, `src/dialog_bluetooth.c:132`, `src/dialog_bluetooth.c:228`, `src/dialog_bluetooth.c:235`, `src/dialog_ft8.c:746` … (15) |
| `lv_table_set_cell_value_fmt` | `src/dialog_bluetooth.c:154`, `src/dialog_bluetooth.c:168` |
| `lv_table_set_col_cnt` | `src/dialog_bluetooth.c:96`, `src/dialog_ft8.c:1175`, `src/dialog_msg_cw.c:83`, `src/dialog_msg_voice.c:496`, `src/dialog_recorder.c:261` |
| `lv_table_set_col_width` | `src/dialog_bluetooth.c:97`, `src/dialog_ft8.c:1176`, `src/dialog_msg_cw.c:84`, `src/dialog_msg_voice.c:497`, `src/dialog_recorder.c:262` |
| `lv_table_set_row_cnt` | `src/dialog_bluetooth.c:131`, `src/dialog_bluetooth.c:234`, `src/dialog_bluetooth.c:241`, `src/dialog_ft8.c:888`, `src/dialog_msg_cw.c:61`, `src/dialog_msg_voice.c:153` … (7) |
| `lv_text_align_t` | `src/python/python_lv_style.c:163` |
| `lv_textarea_create` | `src/textarea_window.c:111` |
| `lv_textarea_get_text` | `src/textarea_window.c:164` |
| `lv_textarea_set_accepted_chars` | `src/dialog_callsign.c:46`, `src/dialog_freq.c:77`, `src/dialog_num.c:57`, `src/dialog_qth.c:57` |
| `lv_textarea_set_max_length` | `src/dialog_callsign.c:52`, `src/dialog_freq.c:78`, `src/dialog_num.c:59`, `src/dialog_qth.c:63`, `src/textarea_window.c:120` |
| `lv_textarea_set_one_line` | `src/textarea_window.c:119` |
| `lv_textarea_set_placeholder_text` | `src/dialog_callsign.c:53`, `src/dialog_freq.c:79`, `src/dialog_num.c:60`, `src/dialog_qth.c:64` |
| `lv_textarea_set_text` | `src/textarea_window.c:168` |
| `lv_tick_get` | `src/widgets/lv_spectrum.c:89`, `src/widgets/lv_spectrum.c:104`, `src/widgets/lv_spectrum.c:161` |
| `lv_tick_inc` | `src/main.c:177` |
| `lv_timer` | `src/python/python_lv_object.c:202`, `src/python/python_lv_object.c:203` |
| `lv_timer_create` | `src/device_monitor.c:77`, `src/dialog_ft8.c:1111`, `src/dialog_msg_voice.c:472`, `src/dsp.c:176`, `src/dsp.c:177`, `src/dsp.c:178` … (13) |
| `lv_timer_del` | `src/dialog_msg_voice.c:434`, `src/dialog_msg_voice.c:672`, `src/keypad.c:136` |
| `lv_timer_delete` | `src/dialog_ft8.c:846`, `src/dialog_msg_voice.c:526`, `src/python/python_lv_object.c:194`, `src/widgets/lv_hiding.c:128` |
| `lv_timer_get_user_data` | `src/python/python_lv_object.c:203`, `src/widgets/lv_hiding.c:87` |
| `lv_timer_handler` | `src/main.c:180` |
| `lv_timer_reset` | `src/dialog_ft8.c:1109`, `src/pannel.c:182`, `src/widgets/lv_hiding.c:75` |
| `lv_timer_set_period` | `src/main.c:124` |
| `lv_timer_set_repeat_count` | `src/dialog_ft8.c:1112`, `src/dialog_msg_voice.c:475`, `src/keypad.c:145`, `src/pannel.c:185`, `src/widgets/lv_hiding.c:78` |
| `lv_timer_t` | `src/backlight.c:23`, `src/backlight.c:25`, `src/device_monitor.c:26`, `src/device_monitor.c:39`, `src/dialog_ft8.c:142`, `src/dialog_ft8.c:1073` … (33) |
| `lv_txt_get_size` | `src/dialog_swrscan.c:168`, `src/dialog_swrscan.c:198`, `src/pannel.c:101`, `src/pannel.c:102`, `src/widgets/lv_bandinfo.c:171`, `src/widgets/lv_xmeter.c:226` |
| `lv_waterfall` | `src/dialog_ft8.c:41`, `src/python/python_lv_waterfall.c:12`, `src/python/python_trx.c:17`, `src/widgets/CMakeLists.txt:2`, `src/widgets/lv_waterfall.c:13` |
| `lv_waterfall_add_data` | `src/dialog_ft8.c:497`, `src/python/python_trx.c:163`, `src/widgets/lv_waterfall.c:234`, `src/widgets/lv_waterfall.h:47` |
| `lv_waterfall_class` | `src/widgets/lv_waterfall.c:40`, `src/widgets/lv_waterfall.c:54`, `src/widgets/lv_waterfall.h:26` |
| `lv_waterfall_clear_data` | `src/dialog_ft8.c:891`, `src/python/python_lv_waterfall.c:46`, `src/python/python_trx.c:137`, `src/python/python_trx.c:150`, `src/widgets/lv_waterfall.c:167`, `src/widgets/lv_waterfall.c:203` … (7) |
| `lv_waterfall_constructor` | `src/widgets/lv_waterfall.c:46`, `src/widgets/lv_waterfall.c:55`, `src/widgets/lv_waterfall.c:286` |
| `lv_waterfall_create` | `src/dialog_ft8.c:1137`, `src/python/python_lv_waterfall.c:24`, `src/widgets/lv_waterfall.c:65`, `src/widgets/lv_waterfall.h:32` |
| `lv_waterfall_destructor` | `src/widgets/lv_waterfall.c:47`, `src/widgets/lv_waterfall.c:56`, `src/widgets/lv_waterfall.c:306` |
| `lv_waterfall_scroll_data` | `src/python/python_trx.c:143`, `src/widgets/lv_waterfall.c:182`, `src/widgets/lv_waterfall.h:46` |
| `lv_waterfall_set_data_size` | `src/dialog_ft8.c:1146`, `src/python/python_lv_waterfall.c:36`, `src/widgets/lv_waterfall.c:104`, `src/widgets/lv_waterfall.h:40` |
| `lv_waterfall_set_grad` | `src/dialog_ft8.c:1143`, `src/python/python_lv_waterfall.c:58`, `src/widgets/lv_waterfall.c:77`, `src/widgets/lv_waterfall.h:38` |
| `lv_waterfall_set_max` | `src/python/python_trx.c:157`, `src/widgets/lv_waterfall.c:143`, `src/widgets/lv_waterfall.h:41` |
| `lv_waterfall_set_min` | `src/python/python_trx.c:156`, `src/widgets/lv_waterfall.c:151`, `src/widgets/lv_waterfall.h:42` |
| `lv_waterfall_set_span` | `src/python/python_trx.c:149`, `src/widgets/lv_waterfall.c:159`, `src/widgets/lv_waterfall.h:43` |
| `lv_waterfall_t` | `src/widgets/lv_waterfall.c:18`, `src/widgets/lv_waterfall.c:48`, `src/widgets/lv_waterfall.c:58`, `src/widgets/lv_waterfall.c:80`, `src/widgets/lv_waterfall.c:109`, `src/widgets/lv_waterfall.c:146` … (15) |
| `lv_waterfall_update_image` | `src/widgets/lv_waterfall.c:48`, `src/widgets/lv_waterfall.c:227`, `src/widgets/lv_waterfall.c:278`, `src/widgets/lv_waterfall.c:316` |
| `lv_xmeter` | `src/python/python_lv_xmeter.c:11`, `src/python/python_trx.c:19`, `src/widgets/CMakeLists.txt:3`, `src/widgets/lv_xmeter.c:13` |
| `lv_xmeter_class` | `src/widgets/lv_xmeter.c:21`, `src/widgets/lv_xmeter.c:49`, `src/widgets/lv_xmeter.h:33` |
| `lv_xmeter_constructor` | `src/widgets/lv_xmeter.c:42`, `src/widgets/lv_xmeter.c:50`, `src/widgets/lv_xmeter.c:132` |
| `lv_xmeter_create` | `src/python/python_lv_xmeter.c:23`, `src/widgets/lv_xmeter.c:60`, `src/widgets/lv_xmeter.h:39` |
| `lv_xmeter_event` | `src/widgets/lv_xmeter.c:43`, `src/widgets/lv_xmeter.c:52`, `src/widgets/lv_xmeter.c:151` |
| `lv_xmeter_label_t` | `src/widgets/lv_xmeter.c:26`, `src/widgets/lv_xmeter.c:35`, `src/widgets/lv_xmeter.c:111` |
| `lv_xmeter_set_label` | `src/python/python_lv_xmeter.c:69`, `src/widgets/lv_xmeter.c:106`, `src/widgets/lv_xmeter.h:48` |
| `lv_xmeter_set_part` | `src/python/python_lv_xmeter.c:56`, `src/python/python_trx.c:305`, `src/widgets/lv_xmeter.c:87`, `src/widgets/lv_xmeter.h:47` |
| `lv_xmeter_set_range` | `src/python/python_lv_xmeter.c:81`, `src/widgets/lv_xmeter.c:119`, `src/widgets/lv_xmeter.h:49` |
| `lv_xmeter_set_slice` | `src/python/python_lv_xmeter.c:44`, `src/widgets/lv_xmeter.c:97`, `src/widgets/lv_xmeter.h:46` |
| `lv_xmeter_set_value` | `src/python/python_lv_xmeter.c:33`, `src/python/python_trx.c:314`, `src/widgets/lv_xmeter.c:71`, `src/widgets/lv_xmeter.h:45` |
| `lv_xmeter_t` | `src/widgets/lv_xmeter.c:36`, `src/widgets/lv_xmeter.c:53`, `src/widgets/lv_xmeter.c:74`, `src/widgets/lv_xmeter.c:90`, `src/widgets/lv_xmeter.c:100`, `src/widgets/lv_xmeter.c:109` … (9) |

## Python: вызовы по имени

Имена self.* не разрешены по типам; учитываются также утилиты и неактивные ветви.

| Вызов | Места (до 6) |
|---|---|
| `BandInfo` | `rootfs/usr/share/brass/python/main_waterfall.py:24` |
| `Buttons` | `rootfs/usr/share/brass/python/brass.py:34` |
| `Clock` | `rootfs/usr/share/brass/python/top.py:34` |
| `Info` | `rootfs/usr/share/brass/python/top.py:19` |
| `MainFreqs` | `rootfs/usr/share/brass/python/brass.py:33` |
| `MainScreen` | `rootfs/usr/share/brass/python/brass.py:40` |
| `MainSpectrum` | `rootfs/usr/share/brass/python/brass.py:22` |
| `MainSpectrum3D` | `rootfs/usr/share/brass/python/brass.py:29` |
| `MainWaterfall` | `rootfs/usr/share/brass/python/brass.py:26` |
| `MicMeter` | `rootfs/usr/share/brass/python/top.py:25` |
| `Msg` | `rootfs/usr/share/brass/python/brass.py:36` |
| `MsgTiny` | `rootfs/usr/share/brass/python/brass.py:37` |
| `PwrMeter` | `rootfs/usr/share/brass/python/top.py:30` |
| `RXFinder` | `rootfs/usr/share/brass/python/main_spectrum.py:34`, `rootfs/usr/share/brass/python/main_waterfall.py:20` |
| `SMeter` | `rootfs/usr/share/brass/python/top.py:22` |
| `TXFinder` | `rootfs/usr/share/brass/python/main_spectrum.py:29` |
| `TXReflex` | `rootfs/usr/share/brass/python/top.py:37` |
| `Top` | `rootfs/usr/share/brass/python/brass.py:32` |
| `ValueError` | `utils/convert_lvgl8_images.py:24`, `utils/convert_lvgl8_images.py:26` |
| `agc_label.add_style` | `rootfs/usr/share/brass/python/info.py:51` |
| `argparse.ArgumentParser` | `utils/convert_lvgl8_images.py:43` |
| `args.directory.glob` | `utils/convert_lvgl8_images.py:47` |
| `att_label.add_style` | `rootfs/usr/share/brass/python/info.py:62`, `rootfs/usr/share/brass/python/info.py:63` |
| `att_label.set_text` | `rootfs/usr/share/brass/python/info.py:61` |
| `atu_label.add_style` | `rootfs/usr/share/brass/python/info.py:67`, `rootfs/usr/share/brass/python/info.py:68` |
| `bandinfo_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:107` |
| `bandinfo_indicator_style.set_border` | `rootfs/usr/share/brass/python/style.py:108` |
| `bandinfo_indicator_style.set_text` | `rootfs/usr/share/brass/python/style.py:109` |
| `bandinfo_marker_style.set_bg` | `rootfs/usr/share/brass/python/style.py:115` |
| `bandinfo_marker_style.set_text` | `rootfs/usr/share/brass/python/style.py:116` |
| `bandinfo_style.set_bg` | `rootfs/usr/share/brass/python/style.py:101` |
| `bandinfo_style.set_border` | `rootfs/usr/share/brass/python/style.py:100` |
| `bandinfo_style.set_radius` | `rootfs/usr/share/brass/python/style.py:99` |
| `bat.add_style` | `rootfs/usr/share/brass/python/clock.py:21` |
| `bat.set_text` | `rootfs/usr/share/brass/python/clock.py:22` |
| `bat_style.set_bg` | `rootfs/usr/share/brass/python/style.py:256` |
| `bat_style.set_border` | `rootfs/usr/share/brass/python/style.py:254` |
| `bat_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:105` |
| `bat_style.set_radius` | `rootfs/usr/share/brass/python/style.py:253` |
| `bat_style.set_text` | `rootfs/usr/share/brass/python/style.py:255` |
| `bitmap` | `utils/bitmaps.py:5`, `utils/bitmaps.py:6`, `utils/bitmaps.py:7`, `utils/bitmaps.py:8`, `utils/bitmaps.py:9`, `utils/bitmaps.py:10` |
| `btn.add_style` | `rootfs/usr/share/brass/python/buttons.py:20` |
| `btn.remove_style_all` | `rootfs/usr/share/brass/python/buttons.py:19` |
| `btn.set_pos` | `rootfs/usr/share/brass/python/buttons.py:21` |
| `button_style.set_bg` | `rootfs/usr/share/brass/python/style.py:202` |
| `button_style.set_border` | `rootfs/usr/share/brass/python/style.py:200` |
| `button_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:68` |
| `button_style.set_radius` | `rootfs/usr/share/brass/python/style.py:199` |
| `button_style.set_text` | `rootfs/usr/share/brass/python/style.py:201` |
| `buttons_style.set_bg` | `rootfs/usr/share/brass/python/style.py:193` |
| `buttons_style.set_border` | `rootfs/usr/share/brass/python/style.py:192` |
| `buttons_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:65` |
| `buttons_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:66` |
| `buttons_style.set_radius` | `rootfs/usr/share/brass/python/style.py:191` |
| `cairo.Context` | `utils/bitmap_1.py:15`, `utils/bitmap_2.py:10` |
| `cairo.ImageSurface` | `utils/bitmap_1.py:14`, `utils/bitmap_2.py:9` |
| `clock_label.add_style` | `rootfs/usr/share/brass/python/clock.py:17` |
| `clock_label_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:103` |
| `clock_style.set_bg` | `rootfs/usr/share/brass/python/style.py:249` |
| `clock_style.set_border` | `rootfs/usr/share/brass/python/style.py:247` |
| `clock_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:99` |
| `clock_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:100` |
| `clock_style.set_radius` | `rootfs/usr/share/brass/python/style.py:246` |
| `clock_style.set_text` | `rootfs/usr/share/brass/python/style.py:248` |
| `convert` | `utils/convert_lvgl8_images.py:50` |
| `ctx.fill` | `utils/bitmap_1.py:51`, `utils/bitmap_1.py:38`, `utils/bitmap_2.py:46`, `utils/bitmap_2.py:33` |
| `ctx.move_to` | `utils/bitmap_1.py:44`, `utils/bitmap_1.py:58`, `utils/bitmap_1.py:31`, `utils/bitmap_1.py:71`, `utils/bitmap_1.py:77`, `utils/bitmap_1.py:84` |
| `ctx.rel_line_to` | `utils/bitmap_1.py:45`, `utils/bitmap_1.py:46`, `utils/bitmap_1.py:47`, `utils/bitmap_1.py:48`, `utils/bitmap_1.py:49`, `utils/bitmap_1.py:50` |
| `ctx.rel_move_to` | `utils/bitmap_1.py:62` |
| `ctx.set_line_cap` | `utils/bitmap_1.py:22`, `utils/bitmap_1.py:72`, `utils/bitmap_1.py:78`, `utils/bitmap_1.py:85`, `utils/bitmap_1.py:91`, `utils/bitmap_1.py:100` |
| `ctx.set_line_join` | `utils/bitmap_1.py:21`, `utils/bitmap_2.py:16` |
| `ctx.set_line_width` | `utils/bitmap_1.py:24`, `utils/bitmap_1.py:55`, `utils/bitmap_1.py:73`, `utils/bitmap_1.py:79`, `utils/bitmap_1.py:86`, `utils/bitmap_1.py:92` |
| `ctx.set_source_rgba` | `utils/bitmap_1.py:42`, `utils/bitmap_1.py:56`, `utils/bitmap_1.py:29`, `utils/bitmap_2.py:37`, `utils/bitmap_2.py:51`, `utils/bitmap_2.py:71` |
| `ctx.stroke` | `utils/bitmap_1.py:66`, `utils/bitmap_1.py:75`, `utils/bitmap_1.py:81`, `utils/bitmap_1.py:88`, `utils/bitmap_1.py:94`, `utils/bitmap_1.py:103` |
| `datetime.now` | `rootfs/usr/share/brass/python/clock.py:29` |
| `destination.write_bytes` | `utils/convert_lvgl8_images.py:38` |
| `dialog_grid_style.set_bg` | `rootfs/usr/share/brass/python/style.py:284` |
| `dialog_grid_style.set_border` | `rootfs/usr/share/brass/python/style.py:285` |
| `dialog_grid_style.set_geom` | `rootfs/usr/share/brass/python/style.py:283` |
| `dialog_grid_style.set_pad` | `rootfs/usr/share/brass/python/style.py:286` |
| `dialog_item_cursor_style.set_bg` | `rootfs/usr/share/brass/python/style.py:344` |
| `dialog_item_cursor_style.set_text` | `rootfs/usr/share/brass/python/style.py:343` |
| `dialog_item_edited_style.set_bg` | `rootfs/usr/share/brass/python/style.py:337` |
| `dialog_item_edited_style.set_text` | `rootfs/usr/share/brass/python/style.py:336` |
| `dialog_item_focus_style.set_bg` | `rootfs/usr/share/brass/python/style.py:330` |
| `dialog_item_focus_style.set_text` | `rootfs/usr/share/brass/python/style.py:329` |
| `dialog_item_style.set_bg` | `rootfs/usr/share/brass/python/style.py:322` |
| `dialog_item_style.set_max` | `rootfs/usr/share/brass/python/style.py:320` |
| `dialog_item_style.set_pad` | `rootfs/usr/share/brass/python/style.py:323` |
| `dialog_item_style.set_radius` | `rootfs/usr/share/brass/python/style.py:319` |
| `dialog_item_style.set_text` | `rootfs/usr/share/brass/python/style.py:321` |
| `dialog_label_style.set_bg` | `rootfs/usr/share/brass/python/style.py:312` |
| `dialog_label_style.set_max` | `rootfs/usr/share/brass/python/style.py:310` |
| `dialog_label_style.set_pad` | `rootfs/usr/share/brass/python/style.py:313` |
| `dialog_label_style.set_text` | `rootfs/usr/share/brass/python/style.py:311` |
| `dialog_no_buttons_style.set_bg` | `rootfs/usr/share/brass/python/style.py:277` |
| `dialog_no_buttons_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:117` |
| `dialog_style.set_bg` | `rootfs/usr/share/brass/python/style.py:272` |
| `dialog_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:114` |
| `dialog_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:115` |
| `dialog_style.set_radius` | `rootfs/usr/share/brass/python/style.py:270` |
| `dialog_style.set_text` | `rootfs/usr/share/brass/python/style.py:271` |
| `dialog_title_label_style.set_bg` | `rootfs/usr/share/brass/python/style.py:303` |
| `dialog_title_label_style.set_max` | `rootfs/usr/share/brass/python/style.py:301` |
| `dialog_title_label_style.set_pad` | `rootfs/usr/share/brass/python/style.py:304` |
| `dialog_title_label_style.set_text` | `rootfs/usr/share/brass/python/style.py:302` |
| `dialog_title_style.set_bg` | `rootfs/usr/share/brass/python/style.py:294` |
| `dialog_title_style.set_max` | `rootfs/usr/share/brass/python/style.py:292` |
| `dialog_title_style.set_pad` | `rootfs/usr/share/brass/python/style.py:295` |
| `dialog_title_style.set_text` | `rootfs/usr/share/brass/python/style.py:293` |
| `dropdown_list_style.set_bg` | `rootfs/usr/share/brass/python/style.py:352` |
| `dropdown_list_style.set_radius` | `rootfs/usr/share/brass/python/style.py:350` |
| `dropdown_list_style.set_text` | `rootfs/usr/share/brass/python/style.py:351` |
| `finder_style.set_bg` | `rootfs/usr/share/brass/python/style.py:49` |
| `finder_style.set_radius` | `rootfs/usr/share/brass/python/style.py:50` |
| `freq.add_style` | `rootfs/usr/share/brass/python/main_freqs.py:25` |
| `freq.msg_subscribe` | `rootfs/usr/share/brass/python/main_freqs.py:27`, `rootfs/usr/share/brass/python/main_freqs.py:28` |
| `ft8_finder_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:422` |
| `ft8_finder_indicator_style.set_border` | `rootfs/usr/share/brass/python/style.py:423` |
| `ft8_finder_style.set_geom` | `rootfs/usr/share/brass/python/style.py:419` |
| `ft8_focused_style.set_bg` | `rootfs/usr/share/brass/python/style.py:435` |
| `ft8_rx_cq_style.set_text` | `rootfs/usr/share/brass/python/style.py:444` |
| `ft8_rx_info_style.set_text` | `rootfs/usr/share/brass/python/style.py:438` |
| `ft8_rx_msg_style.set_text` | `rootfs/usr/share/brass/python/style.py:441` |
| `ft8_rx_to_me_style.set_text` | `rootfs/usr/share/brass/python/style.py:447` |
| `ft8_table_style.set_bg` | `rootfs/usr/share/brass/python/style.py:428` |
| `ft8_table_style.set_border` | `rootfs/usr/share/brass/python/style.py:429` |
| `ft8_table_style.set_geom` | `rootfs/usr/share/brass/python/style.py:427` |
| `ft8_table_style.set_radius` | `rootfs/usr/share/brass/python/style.py:430` |
| `ft8_tx_msg_style.set_text` | `rootfs/usr/share/brass/python/style.py:450` |
| `ft8_waterfall_style.set_geom` | `rootfs/usr/share/brass/python/style.py:416` |
| `info_agc_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:82` |
| `info_att_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:88` |
| `info_atu_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:91` |
| `info_mode_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:79` |
| `info_off_style.set_text` | `rootfs/usr/share/brass/python/style.py:214` |
| `info_pre_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:85` |
| `info_split_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:76` |
| `info_style.set_bg` | `rootfs/usr/share/brass/python/style.py:211` |
| `info_style.set_border` | `rootfs/usr/share/brass/python/style.py:209` |
| `info_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:72` |
| `info_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:73` |
| `info_style.set_radius` | `rootfs/usr/share/brass/python/style.py:208` |
| `info_style.set_text` | `rootfs/usr/share/brass/python/style.py:210` |
| `int` | `rootfs/usr/share/brass/python/bandinfo.py:28`, `rootfs/usr/share/brass/python/main_freqs.py:50`, `rootfs/usr/share/brass/python/main_freqs.py:51`, `rootfs/usr/share/brass/python/main_freqs.py:50`, `rootfs/usr/share/brass/python/main_freqs.py:51` |
| `keyboard_style.set_bg` | `rootfs/usr/share/brass/python/style.py:410` |
| `keyboard_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:121` |
| `keyboard_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:122`, `rootfs/usr/share/brass/python/style.py:409` |
| `keyboard_style.set_radius` | `rootfs/usr/share/brass/python/style.py:408` |
| `keyboard_style.set_text` | `rootfs/usr/share/brass/python/style.py:411` |
| `label.add_style` | `rootfs/usr/share/brass/python/msg.py:18`, `rootfs/usr/share/brass/python/msg_tiny.py:18` |
| `label.set_text` | `rootfs/usr/share/brass/python/msg.py:19`, `rootfs/usr/share/brass/python/msg_tiny.py:19` |
| `left.add_style` | `rootfs/usr/share/brass/python/main_freqs.py:33` |
| `left.msg_subscribe` | `rootfs/usr/share/brass/python/main_freqs.py:40`, `rootfs/usr/share/brass/python/main_freqs.py:41` |
| `len` | `utils/convert_lvgl8_images.py:25`, `utils/convert_lvgl8_images.py:26` |
| `lv.bandinfo.__init__` | `rootfs/usr/share/brass/python/bandinfo.py:10` |
| `lv.btn` | `rootfs/usr/share/brass/python/buttons.py:16` |
| `lv.finder.__init__` | `rootfs/usr/share/brass/python/rx_finder.py:10`, `rootfs/usr/share/brass/python/tx_finder.py:10`, `rootfs/usr/share/brass/python/tx_reflex.py:10` |
| `lv.grad` | `rootfs/usr/share/brass/python/style.py:85`, `rootfs/usr/share/brass/python/style.py:174` |
| `lv.hiding.__init__` | `rootfs/usr/share/brass/python/msg.py:9`, `rootfs/usr/share/brass/python/msg_tiny.py:10` |
| `lv.label` | `rootfs/usr/share/brass/python/clock.py:16`, `rootfs/usr/share/brass/python/clock.py:20`, `rootfs/usr/share/brass/python/info.py:42`, `rootfs/usr/share/brass/python/info.py:46`, `rootfs/usr/share/brass/python/info.py:50`, `rootfs/usr/share/brass/python/info.py:54` |
| `lv.load_font` | `rootfs/usr/share/brass/python/style.py:6`, `rootfs/usr/share/brass/python/style.py:7`, `rootfs/usr/share/brass/python/style.py:9`, `rootfs/usr/share/brass/python/style.py:10`, `rootfs/usr/share/brass/python/style.py:12`, `rootfs/usr/share/brass/python/style.py:13` |
| `lv.obj.__init__` | `rootfs/usr/share/brass/python/brass.py:18`, `rootfs/usr/share/brass/python/buttons.py:9`, `rootfs/usr/share/brass/python/clock.py:11`, `rootfs/usr/share/brass/python/info.py:10`, `rootfs/usr/share/brass/python/main_freqs.py:10`, `rootfs/usr/share/brass/python/top.py:14` |
| `lv.spectrum.__init__` | `rootfs/usr/share/brass/python/main_spectrum.py:14` |
| `lv.spectrum3d.__init__` | `rootfs/usr/share/brass/python/main_spectrum3d.py:11` |
| `lv.style` | `rootfs/usr/share/brass/python/layout.py:11`, `rootfs/usr/share/brass/python/layout.py:14`, `rootfs/usr/share/brass/python/layout.py:34`, `rootfs/usr/share/brass/python/layout.py:37`, `rootfs/usr/share/brass/python/layout.py:50`, `rootfs/usr/share/brass/python/layout.py:58` |
| `lv.waterfall.__init__` | `rootfs/usr/share/brass/python/main_waterfall.py:10` |
| `lv.xmeter.__init__` | `rootfs/usr/share/brass/python/mic_meter.py:9`, `rootfs/usr/share/brass/python/pwr_meter.py:9`, `rootfs/usr/share/brass/python/smeter.py:9` |
| `main` | `utils/convert_lvgl8_images.py:54` |
| `main_freqs_center_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:22` |
| `main_freqs_center_style.set_text` | `rootfs/usr/share/brass/python/style.py:130` |
| `main_freqs_left_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:24` |
| `main_freqs_left_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:25` |
| `main_freqs_left_style.set_text` | `rootfs/usr/share/brass/python/style.py:135` |
| `main_freqs_right_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:27` |
| `main_freqs_right_style.set_text` | `rootfs/usr/share/brass/python/style.py:140` |
| `main_freqs_style.set_bg` | `rootfs/usr/share/brass/python/style.py:124`, `rootfs/usr/share/brass/python/style.py:125` |
| `main_freqs_style.set_border` | `rootfs/usr/share/brass/python/style.py:123` |
| `main_freqs_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:19` |
| `main_freqs_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:20` |
| `main_freqs_style.set_radius` | `rootfs/usr/share/brass/python/style.py:122` |
| `mic_meter.add_flag` | `rootfs/usr/share/brass/python/top.py:26` |
| `mode_label.add_style` | `rootfs/usr/share/brass/python/info.py:47` |
| `msg_label_normal_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:44` |
| `msg_label_normal_style.set_text` | `rootfs/usr/share/brass/python/style.py:152` |
| `msg_label_select_style.set_text` | `rootfs/usr/share/brass/python/style.py:157` |
| `msg_style.set_bg` | `rootfs/usr/share/brass/python/style.py:146` |
| `msg_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:42` |
| `msg_style.set_text` | `rootfs/usr/share/brass/python/style.py:147` |
| `msg_tiny_label_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:51` |
| `msg_tiny_style.set_bg` | `rootfs/usr/share/brass/python/style.py:164` |
| `msg_tiny_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:48` |
| `msg_tiny_style.set_text` | `rootfs/usr/share/brass/python/style.py:163` |
| `now.strftime` | `rootfs/usr/share/brass/python/clock.py:30` |
| `pannel_style.set_bg` | `rootfs/usr/share/brass/python/style.py:264` |
| `pannel_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:109` |
| `pannel_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:110` |
| `pannel_style.set_radius` | `rootfs/usr/share/brass/python/style.py:262` |
| `pannel_style.set_text` | `rootfs/usr/share/brass/python/style.py:263` |
| `parser.add_argument` | `utils/convert_lvgl8_images.py:44` |
| `parser.parse_args` | `utils/convert_lvgl8_images.py:45` |
| `pre_label.add_style` | `rootfs/usr/share/brass/python/info.py:56`, `rootfs/usr/share/brass/python/info.py:57` |
| `pre_label.set_text` | `rootfs/usr/share/brass/python/info.py:55` |
| `print` | `utils/convert_lvgl8_images.py:39` |
| `pwr_meter.add_flag` | `rootfs/usr/share/brass/python/top.py:31` |
| `range` | `rootfs/usr/share/brass/python/buttons.py:15` |
| `rec_off_style.set_line` | `rootfs/usr/share/brass/python/style.py:69` |
| `rec_on_style.set_line` | `rootfs/usr/share/brass/python/style.py:74` |
| `right.add_style` | `rootfs/usr/share/brass/python/main_freqs.py:37` |
| `rx_finder_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:63` |
| `rx_finder_indicator_style.set_line` | `rootfs/usr/share/brass/python/style.py:64` |
| `self.add_style` | `rootfs/usr/share/brass/python/bandinfo.py:15`, `rootfs/usr/share/brass/python/bandinfo.py:16`, `rootfs/usr/share/brass/python/bandinfo.py:17`, `rootfs/usr/share/brass/python/buttons.py:12`, `rootfs/usr/share/brass/python/clock.py:14`, `rootfs/usr/share/brass/python/info.py:13` |
| `self.agc_label.set_text` | `rootfs/usr/share/brass/python/info.py:80` |
| `self.atu_label.set_text` | `rootfs/usr/share/brass/python/info.py:86` |
| `self.bandinfo.add_style` | `rootfs/usr/share/brass/python/main_waterfall.py:25` |
| `self.btn.append` | `rootfs/usr/share/brass/python/buttons.py:17` |
| `self.clear_data` | `rootfs/usr/share/brass/python/main_spectrum.py:27`, `rootfs/usr/share/brass/python/main_spectrum3d.py:18`, `rootfs/usr/share/brass/python/main_waterfall.py:17` |
| `self.clear_flag` | `rootfs/usr/share/brass/python/bandinfo.py:12`, `rootfs/usr/share/brass/python/brass.py:20`, `rootfs/usr/share/brass/python/buttons.py:11`, `rootfs/usr/share/brass/python/clock.py:13`, `rootfs/usr/share/brass/python/info.py:12`, `rootfs/usr/share/brass/python/main_freqs.py:12` |
| `self.clock_label.set_text` | `rootfs/usr/share/brass/python/clock.py:30` |
| `self.freq.set_text` | `rootfs/usr/share/brass/python/main_freqs.py:45`, `rootfs/usr/share/brass/python/main_freqs.py:47` |
| `self.label.add_style` | `rootfs/usr/share/brass/python/msg.py:33`, `rootfs/usr/share/brass/python/msg.py:36`, `rootfs/usr/share/brass/python/msg.py:38` |
| `self.label.set_text` | `rootfs/usr/share/brass/python/msg.py:41`, `rootfs/usr/share/brass/python/msg_tiny.py:26` |
| `self.left.set_text` | `rootfs/usr/share/brass/python/main_freqs.py:53` |
| `self.makeFreq` | `rootfs/usr/share/brass/python/main_freqs.py:20` |
| `self.makeRange` | `rootfs/usr/share/brass/python/main_freqs.py:21` |
| `self.mic_meter.add_flag` | `rootfs/usr/share/brass/python/top.py:54`, `rootfs/usr/share/brass/python/top.py:66` |
| `self.mic_meter.clear_flag` | `rootfs/usr/share/brass/python/top.py:47`, `rootfs/usr/share/brass/python/top.py:64` |
| `self.mode_label.set_text` | `rootfs/usr/share/brass/python/info.py:77` |
| `self.move_foreground` | `rootfs/usr/share/brass/python/msg.py:40`, `rootfs/usr/share/brass/python/msg_tiny.py:25` |
| `self.msg_subscribe` | `rootfs/usr/share/brass/python/bandinfo.py:19`, `rootfs/usr/share/brass/python/bandinfo.py:20`, `rootfs/usr/share/brass/python/bandinfo.py:21`, `rootfs/usr/share/brass/python/bandinfo.py:22`, `rootfs/usr/share/brass/python/info.py:71`, `rootfs/usr/share/brass/python/info.py:72` |
| `self.pwr_meter.add_flag` | `rootfs/usr/share/brass/python/top.py:57` |
| `self.pwr_meter.clear_flag` | `rootfs/usr/share/brass/python/top.py:50` |
| `self.right.set_text` | `rootfs/usr/share/brass/python/main_freqs.py:54` |
| `self.rx_finder.add_style` | `rootfs/usr/share/brass/python/main_spectrum.py:35`, `rootfs/usr/share/brass/python/main_waterfall.py:21` |
| `self.set_center` | `rootfs/usr/share/brass/python/bandinfo.py:25` |
| `self.set_data_size` | `rootfs/usr/share/brass/python/main_spectrum.py:26`, `rootfs/usr/share/brass/python/main_spectrum3d.py:17`, `rootfs/usr/share/brass/python/main_waterfall.py:16` |
| `self.set_grad` | `rootfs/usr/share/brass/python/main_spectrum3d.py:19`, `rootfs/usr/share/brass/python/main_waterfall.py:18` |
| `self.set_label` | `rootfs/usr/share/brass/python/mic_meter.py:21`, `rootfs/usr/share/brass/python/mic_meter.py:22`, `rootfs/usr/share/brass/python/mic_meter.py:23`, `rootfs/usr/share/brass/python/mic_meter.py:24`, `rootfs/usr/share/brass/python/mic_meter.py:25`, `rootfs/usr/share/brass/python/mic_meter.py:26` |
| `self.set_part` | `rootfs/usr/share/brass/python/mic_meter.py:28`, `rootfs/usr/share/brass/python/mic_meter.py:29`, `rootfs/usr/share/brass/python/mic_meter.py:30`, `rootfs/usr/share/brass/python/pwr_meter.py:28`, `rootfs/usr/share/brass/python/pwr_meter.py:29`, `rootfs/usr/share/brass/python/pwr_meter.py:30` |
| `self.set_range` | `rootfs/usr/share/brass/python/mic_meter.py:18`, `rootfs/usr/share/brass/python/pwr_meter.py:18`, `rootfs/usr/share/brass/python/smeter.py:18` |
| `self.set_slice` | `rootfs/usr/share/brass/python/mic_meter.py:19`, `rootfs/usr/share/brass/python/pwr_meter.py:19`, `rootfs/usr/share/brass/python/smeter.py:19` |
| `self.set_span` | `rootfs/usr/share/brass/python/bandinfo.py:28` |
| `self.set_style_opa` | `rootfs/usr/share/brass/python/msg_tiny.py:15` |
| `self.set_timeout` | `rootfs/usr/share/brass/python/bandinfo.py:13`, `rootfs/usr/share/brass/python/msg.py:14`, `rootfs/usr/share/brass/python/msg.py:27`, `rootfs/usr/share/brass/python/msg.py:29`, `rootfs/usr/share/brass/python/msg_tiny.py:13` |
| `self.smeter.add_flag` | `rootfs/usr/share/brass/python/top.py:44`, `rootfs/usr/share/brass/python/top.py:63` |
| `self.smeter.clear_flag` | `rootfs/usr/share/brass/python/top.py:59`, `rootfs/usr/share/brass/python/top.py:67` |
| `self.split_label.set_text` | `rootfs/usr/share/brass/python/info.py:83` |
| `self.timer_create` | `rootfs/usr/share/brass/python/clock.py:25` |
| `self.touch` | `rootfs/usr/share/brass/python/bandinfo.py:31`, `rootfs/usr/share/brass/python/msg.py:42`, `rootfs/usr/share/brass/python/msg_tiny.py:27` |
| `self.tx_finder.add_style` | `rootfs/usr/share/brass/python/main_spectrum.py:30` |
| `self.update` | `rootfs/usr/share/brass/python/clock.py:26` |
| `self.view_freq` | `rootfs/usr/share/brass/python/main_freqs.py:60`, `rootfs/usr/share/brass/python/main_freqs.py:66` |
| `self.view_range` | `rootfs/usr/share/brass/python/main_freqs.py:72`, `rootfs/usr/share/brass/python/main_freqs.py:78` |
| `slider_indicator_edited_style.set_bg` | `rootfs/usr/share/brass/python/style.py:372` |
| `slider_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:361` |
| `slider_indicator_style.set_radius` | `rootfs/usr/share/brass/python/style.py:362` |
| `slider_knob_edited_style.set_bg` | `rootfs/usr/share/brass/python/style.py:375` |
| `slider_knob_style.set_bg` | `rootfs/usr/share/brass/python/style.py:367` |
| `slider_knob_style.set_border` | `rootfs/usr/share/brass/python/style.py:366` |
| `slider_knob_style.set_pad` | `rootfs/usr/share/brass/python/style.py:369` |
| `slider_knob_style.set_radius` | `rootfs/usr/share/brass/python/style.py:368` |
| `slider_style.set_pad` | `rootfs/usr/share/brass/python/style.py:357` |
| `smeter_part1_style.set_bg` | `rootfs/usr/share/brass/python/style.py:231` |
| `smeter_part2_style.set_bg` | `rootfs/usr/share/brass/python/style.py:234` |
| `smeter_part3_style.set_bg` | `rootfs/usr/share/brass/python/style.py:237` |
| `smeter_part4_style.set_bg` | `rootfs/usr/share/brass/python/style.py:240` |
| `smeter_slice_style.set_geom` | `rootfs/usr/share/brass/python/style.py:227` |
| `smeter_slice_style.set_pad` | `rootfs/usr/share/brass/python/style.py:228` |
| `smeter_style.set_bg` | `rootfs/usr/share/brass/python/style.py:222` |
| `smeter_style.set_border` | `rootfs/usr/share/brass/python/style.py:221` |
| `smeter_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:95` |
| `smeter_style.set_radius` | `rootfs/usr/share/brass/python/style.py:220` |
| `smeter_style.set_text` | `rootfs/usr/share/brass/python/style.py:223` |
| `sorted` | `utils/convert_lvgl8_images.py:47` |
| `source.name.endswith` | `utils/convert_lvgl8_images.py:48` |
| `source.read_bytes` | `utils/convert_lvgl8_images.py:15` |
| `source.with_suffix` | `utils/convert_lvgl8_images.py:50` |
| `spectrum_lines_style.set_line` | `rootfs/usr/share/brass/python/style.py:37` |
| `spectrum_peaks_style.set_line` | `rootfs/usr/share/brass/python/style.py:43` |
| `spectrum_rx_finder_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:15` |
| `spectrum_style.set_bg` | `rootfs/usr/share/brass/python/style.py:32` |
| `spectrum_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:8` |
| `spectrum_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:9` |
| `spectrum_style.set_radius` | `rootfs/usr/share/brass/python/style.py:31` |
| `spectrum_tx_finder_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:12` |
| `split_label.add_style` | `rootfs/usr/share/brass/python/info.py:43` |
| `struct.pack` | `utils/convert_lvgl8_images.py:28` |
| `struct.unpack_from` | `utils/convert_lvgl8_images.py:16` |
| `surface.write_to_png` | `utils/bitmap_1.py:124`, `utils/bitmap_2.py:89` |
| `switch_indicator_checked_style.set_bg` | `rootfs/usr/share/brass/python/style.py:390` |
| `switch_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:386` |
| `switch_indicator_style.set_radius` | `rootfs/usr/share/brass/python/style.py:387` |
| `switch_knob_checked_style.set_bg` | `rootfs/usr/share/brass/python/style.py:402` |
| `switch_knob_style.set_bg` | `rootfs/usr/share/brass/python/style.py:397` |
| `switch_knob_style.set_border` | `rootfs/usr/share/brass/python/style.py:396` |
| `switch_knob_style.set_pad` | `rootfs/usr/share/brass/python/style.py:399` |
| `switch_knob_style.set_radius` | `rootfs/usr/share/brass/python/style.py:398` |
| `switch_style.set_pad` | `rootfs/usr/share/brass/python/style.py:380` |
| `top_style.set_bg` | `rootfs/usr/share/brass/python/style.py:172` |
| `top_style.set_border` | `rootfs/usr/share/brass/python/style.py:171` |
| `top_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:55` |
| `top_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:56` |
| `top_style.set_radius` | `rootfs/usr/share/brass/python/style.py:170` |
| `trx.connect_button` | `rootfs/usr/share/brass/python/buttons.py:23` |
| `trx.connect_mic_meter` | `rootfs/usr/share/brass/python/mic_meter.py:32` |
| `trx.connect_pwr_meter` | `rootfs/usr/share/brass/python/pwr_meter.py:32` |
| `trx.connect_rx_finder` | `rootfs/usr/share/brass/python/main_spectrum.py:37`, `rootfs/usr/share/brass/python/main_waterfall.py:22` |
| `trx.connect_smeter` | `rootfs/usr/share/brass/python/smeter.py:33` |
| `trx.connect_spectrum` | `rootfs/usr/share/brass/python/brass.py:23` |
| `trx.connect_spectrum3d` | `rootfs/usr/share/brass/python/brass.py:30` |
| `trx.connect_tx_finder` | `rootfs/usr/share/brass/python/main_spectrum.py:32`, `rootfs/usr/share/brass/python/top.py:38` |
| `trx.connect_waterfall` | `rootfs/usr/share/brass/python/brass.py:27` |
| `tx_finder_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:56` |
| `tx_finder_indicator_style.set_line` | `rootfs/usr/share/brass/python/style.py:57` |
| `tx_reflex_grad.set_dir` | `rootfs/usr/share/brass/python/style.py:176` |
| `tx_reflex_grad.set_stop` | `rootfs/usr/share/brass/python/style.py:178`, `rootfs/usr/share/brass/python/style.py:179`, `rootfs/usr/share/brass/python/style.py:180`, `rootfs/usr/share/brass/python/style.py:181` |
| `tx_reflex_grad.set_stops_count` | `rootfs/usr/share/brass/python/style.py:177` |
| `tx_reflex_indicator_style.set_bg` | `rootfs/usr/share/brass/python/style.py:185` |
| `tx_reflex_indicator_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:61` |
| `tx_reflex_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:59` |
| `waterfall_bandinfo_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:38` |
| `waterfall_grad.set_dir` | `rootfs/usr/share/brass/python/style.py:87` |
| `waterfall_grad.set_stop` | `rootfs/usr/share/brass/python/style.py:89`, `rootfs/usr/share/brass/python/style.py:90`, `rootfs/usr/share/brass/python/style.py:91`, `rootfs/usr/share/brass/python/style.py:92`, `rootfs/usr/share/brass/python/style.py:93` |
| `waterfall_grad.set_stops_count` | `rootfs/usr/share/brass/python/style.py:88` |
| `waterfall_rx_finder_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:35` |
| `waterfall_style.set_bg` | `rootfs/usr/share/brass/python/style.py:80` |
| `waterfall_style.set_geom` | `rootfs/usr/share/brass/python/layout.py:31` |
| `waterfall_style.set_pad` | `rootfs/usr/share/brass/python/layout.py:32` |
| `waterfall_style.set_radius` | `rootfs/usr/share/brass/python/style.py:81` |
