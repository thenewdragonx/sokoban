# Sokoban 0.5.0
C++20, Qt 6.11 Widgets, OpenGL/OpenGLWidgets, Multimedia. No external runtime libraries beyond Qt and platform dependencies.

Build: `cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.11/platform`, `cmake --build build --config Release`, `ctest --test-dir build -C Release --output-on-failure`. Alternatively run Qt 6.11 qmake on Sokoban.pro and the platform make tool. Desktop CI inherited from 0.3.0. Mobile builds require matching Qt SDK and platform toolchains; not verified.

Audio: eight original looping 16-note themes with bass and harmonics, eight synthesized effects, up to 32 concurrent effects, independent saved volumes, fade-out/in on theme changes. PCM generated on demand; no audio assets needed. Unsupported output format or missing device results in silence. Mono duplicated across output channels. No hotplug handling. Mutex-based mixer is not hard real-time.

Graphics: eight distinct procedural surface motifs added to existing palette and animated character. Hybrid GLSL background and QPainter objects retained; full shader renderer and mobile verification remain outstanding. No raster assets. Controls: arrows/WASD, Space push toggle, Z undo, R restart, Enter next after victory, Escape menu, F11 fullscreen, mouse/touch-emulated swipe.

Tests actually run: GCC C++20 game_test and audio_test passed; all three levels solvable; eight distinct themes/effects, mute, decay and polyphony checked. CMake configuration failed because Qt6Config.cmake is absent. GUI/audio device playback and CI not run.

## 0.5.0
100 deterministic distinct generated levels, 20 per category (1–5 boxes). Independent pushing lanes with random obstacles outside the guaranteed route; difficulty is structural, not calibrated by human play. The original three maps remain regression fixtures in tests only in part; the campaign is replaced. All generated solution witnesses replay successfully. BFS (uniform-cost search) and A* use a bounded state search; tested on the first 20 levels. Deadlock checks cover non-goal corners and blocked 2x2 squares, not all possible deadlocks. Records and completion flags are stored per level in QSettings; current level is retained, not the current board. Themes rotate when selecting or advancing levels. Fixed invalid HSV values and stale animation state on level load. Rendering remains hybrid OpenGL/QPainter. Qt GUI and mobile builds are not verified locally.

Standalone tests: `g++ -std=c++20 -O2 tests/game_test.cpp -o game_test && ./game_test` and equivalent for audio_test.cpp. Both passed.

## 0.6.0
H — hint, P — automatic solution, C — cancel, Y — redo. Search runs on a C++20 jthread with cooperative cancellation. Sessions store board and undo/redo history in QSettings. Assisted wins do not update records. Reverse-push reachability detects static dead squares. Existing 100 levels retained for compatibility. Graphics remain hybrid. Qt GUI and mobile builds not verified. Autonomous game, audio and session tests passed with g++ C++20.

## 0.7.0
Level editor: Menu → Level editor. Select a brush and click a cell. Import/export single rectangular enclosed XSB or JSON {"version":1,"xsb":"..."}. Generate uses reverse pulls on a fixed four-box warehouse; Check runs bounded A* with cancellation; Play starts a custom level. Custom sessions are not persisted and do not affect campaign records. Hint arrow and three campaign milestones added. Modal dialogs and popup menus excluded from timer. Hybrid rendering retained. No Qt SDK available for GUI compilation; four standalone C++20 test suites passed, including 100 reverse-generated solution replays. Generator does not guarantee difficulty or unique layouts. No multi-level XSB support. Editor size follows imported or generated map.

## 0.8.0 — мобильная адаптация
- Android/iOS: полноэкранный режим, запрос OpenGL ES 2.0, обработка QTouchEvent, свайпы и виртуальная панель направления (один ход при отпускании). Безопасные области QWindow::safeAreaMargins, масштабирование с дополнительной полосой управления.
- При уходе в фон: отмена поиска, остановка таймера, приостановка QAudioSink, синхронизация QSettings. При возврате — возобновление. Пользовательская партия сохраняется отдельно, включая исходный XSB.
- Редактор: изменение размеров до 40×40, кнопки в три колонки. Генератор добавляет случайные внутренние стены; обратный маршрут гарантирует решение, но сложность не гарантируется.
- CI: добавлены экспериментальные задания Android arm64 и iOS simulator. Версии SDK/NDK и доступность пакетов Qt необходимо проверить по журналам Actions. Подпись iOS и публикация не настроены.
- Проверено локально: пять автономных тестов C++20 (game, audio, session, editor, touch), включая 100 кампаний и 100 seed генератора. Qt SDK отсутствует, сборка приложения и мобильные задания не запускались. Полностью шейдерная графика, импорт коллекций XSB, сложные взаимозависимые лабиринты, полноценная система наград и проверка реальных устройств остаются открытыми.

## 0.9.0 — оптимизация (предрелизная версия)
- BFS/A*: обратная достижимость вычисляется один раз на поиск; очередь хранит индексы, маршрут восстанавливается по родителям. История игры не используется в поиске.
- Кэш трёх типов плиток с учётом темы, масштаба и DPR (до 512 пикселей на плитку); проверка тупика кэшируется по геометрии и ящикам.
- Таймер 50 мс в покое, 16 мс при анимации; периодическое сохранение раз в 15 секунд вместо каждой секунды (сохранение при ходе и уходе в фон сохранено).
- Аудио: резервирование 32 голосов, чтение громкости один раз на блок. Мьютекс сохранён.
- Стресс-тест: четыре параллельных решателя, параллельные управление и рендеринг синтезатора.
- Все шесть автономных тестов G++ C++20 прошли. Qt SDK отсутствует, сборка GUI и мобильных приложений не проверена. Производительность GPU, батарея и отсутствие гонок не подтверждены измерениями. Полностью шейдерная графика, сложные взаимозависимые лабиринты, коллекции XSB и расширенные награды остаются незавершёнными. CI пяти платформ сохранён, не запускался.

## 0.9.1 (incremental development)
- XSB collections separated by blank lines or semicolon comments, up to 500 closed rectangular boards; editor selects one board. Existing JSON and single-level export retained.
- Campaign achievements at 25, 50 and 75 completed levels in addition to existing milestones.
- Solver avoids allocating undo history for search moves.
- `cmake -S . -B core -DSOKOBAN_CORE_ONLY=ON -DCMAKE_BUILD_TYPE=Release`, `cmake --build core`, `ctest --test-dir core --output-on-failure`, `./core/benchmark`.
- Seven CTest tests passed locally; benchmark BFS 0.796 ms, A* 0.226 ms for 20 introductory levels (116 moves each, single run). ThreadSanitizer stress test passed locally. CI adds a sanitizer job and desktop build artifacts; remote jobs not executed.
- Qt SDK absent; full GUI build blocked. Hybrid QPainter/OpenGL rendering, advanced interdependent maze generation and mobile verification remain unfinished. This is not a stable release.

## 0.9.2
Новый Objects renderer: GLSL 1.x / ES 2.0, плитки, цели, ящики и составной персонаж с интерполяцией. QPainter остаётся для интерфейса и резервного пути. Внешний вид шейдерных объектов отличается от прежних; проверка на GPU не выполнена. Генератор complexLevel выбирает из 32 кандидатов по числу смещённых ящиков и длине обратного маршрута; сложность и взаимозависимость не гарантированы. Редактор заменяет прежнего персонажа при установке нового. CTest 8/8, Qt SDK отсутствует. См. reports/validation.md.

## 0.9.3
Expert button selects a reverse-generated board with an A* route of at least 30 moves, a box moved on both axes, and a return to a previously moved box. Search is bounded and may fail; this is a route-based criterion, not proof that every solution requires interleaving. Expert generation runs synchronously in the editor. Shader worker restores shoes, eyes, shadow and pushing arms; UI and fallback remain QPainter. Added Qt offscreen framebuffer and JSON smoke test (not run locally; Qt SDK missing). CI adds three sanitizer configurations and Linux Xvfb. Mobile builds remain unverified. See reports for actual results.

## 0.9.4
Expert and Certified editor operations run in a cancellable jthread. Certified uses exhaustive labeled-box search forbidding return to a previously pushed box; only Impossible certifies mandatory interleaving. Search budget may prevent certification; seed 42 hit the limit in testing. This does not prove geometric dependence of every pair of boxes. Joystick repeats while held. Desktop CPack ZIP deployment and mobile CI artifact collection are configured but untested. iOS artifact is an unsigned simulator bundle, not an IPA. Qt integration now requests desktop and ES contexts and exercises all themes. Qt SDK unavailable locally; no GPU or mobile validation. Core tests 10/10 passed. See reports.

## 0.9.5 — release candidate development
Restricted search now collapses walking into connected reachable regions and expands pushes only. Certified mode uses a verified two-box template and four reflections, re-solving and re-certifying every variant (38 shortest moves). This is not an unlimited generator of distinct layouts. Expert and Generate modes remain available. Editor prevents concurrent mutations while a worker runs; touch release clears held movement even with no points, and modal dialogs suppress joystick repeats. Shader blending preserves framebuffer alpha. Qt integration adds certified XSB/JSON round trips. CI requests Android APK explicitly and checks desktop artifact existence. No Qt SDK or remote CI available; GPU, mobile and packages remain unverified. See reports for current test results.

## 0.9.6 (pre-RC1)
Compact phase mask (up to 64 boxes), shared immutable visited keys and explicit stored-state limit. Certified editor chooses 2–6 total boxes; variants mutate the original geometry and recheck shortest route and phase proof. Additional boxes are already solved in isolated cells: this is not a generator of 3–6 mutually dependent boxes. Some seeds may exhaust the generation budget. See reports for actual tests and remaining limitations. Qt integration extended to cover variant JSON round trips; Qt SDK unavailable locally. Existing five-platform CI and packaging retained, not executed.

## 0.9.7
Active extra boxes replace isolated solved boxes. Verified seed 0 for 2–4 boxes; 5–6 remain unverified. The restricted search supports a per-box restriction mask and a byte budget for persistent PMR allocations (not total process memory). See reports/validation.md for limitations and actual tests. No Qt SDK available; no GUI or package validation.

## 0.9.8 (development snapshot)
A* uses compact sorted coordinate keys and PMR budget for persistent search containers. Optional fifth argument to solve sets bytes (default 64 MiB). Temporary reverse reachability and output path are outside this budget. allBoxPhaseStatus tests each physical box separately; Impossible is meaningful only with an independently verified solution. Existing templates fail the stronger criterion. Five/six active boxes and independent maze generation remain unresolved. Editor allows explicit box count; multi-touch cancels joystick. Qt SDK unavailable, so GUI and five platform builds remain unverified. See reports/validation.md and current logs.

## 0.9.8-hotfix
Fixed QPainter::drawLine argument count in Castle motif, and misleading indentation in Backdrop and Objects initialization. The brick seam keeps the original horizontal offset selection. Core-only CTest: 12/12, 1.79 s (reports/hotfix-ctest.txt). Qt/MinGW compilation was not performed here; earlier sanitizer logs are from 0.9.8, not this hotfix. The long-line diagnostic in editor.h remains informational.

## 0.9.8.1 portability hotfix

All project uses of jthread/stop_token/stop_source now use the C++20-only
`soko` compatibility module. Cancellation is cooperative; thread ownership
must not be manipulated concurrently, and a worker must not destroy itself.
Windows and Android CI request a 6.11 patch version through aqt's version spec;
this is not a retry of a failed download. Python 3.12 is explicitly selected.
Linux/macOS/iOS retain 6.11.2. Remote SDK availability remains unverified.
See reports/validation.md for current results; reports-0.9.8-hotfix is historical.

## 0.9.8.2
- CMake/qmake version 0.9.8.2; explicit CPack package version and filename.
- iOS CMake excludes static multimedia backend plugins (PCM QAudioSink retained); qmake excludes ffmpegmediaplugin. Actual link and audio output require Apple SDK verification.
- iOS simulator ARM64 and binary architecture verification in CI.
- Windows/Android query available Qt 6.11 patch versions, architecture and Multimedia before installation. Python 3.12 is CI tooling only. No change to application dependencies.
- CI logs commit and project version. Replace the hidden `.github` directory when updating the repository.
- See reports/validation.md for actual test outcomes and limitations. Previous expert generator limitations remain.

## 0.9.8.3
CI: separate ARM64 device/simulator jobs; validate Mach-O platform with vtool before linking. Both jobs currently install the same Qt iOS package; a device-only SDK will fail simulator preflight explicitly. Supply a compatible simulator SDK to enable that job. SDK discovery uses unfiltered version listings and retries metadata queries on three mirrors; installation uses the selected mirror via aqt-args. Live mirror and action compatibility are not verified locally. No checksum bypass. Linux/macOS build configuration and CPack retained. Application sources and tests unchanged. Release 13/13 (1.77 s). Sanitizer builds interrupted by execution time limit; partial CTest results in reports (missing executables are Not Run). No remote jobs or Apple tools executed locally.

## 0.9.8.4

Исправлен порядок аргументов lipo, проверка архитектуры теперь прекращает сборку при ошибке. iOS упаковывается в ZIP через ditto (без подписи). Для симулятора предусмотрена отдельная сборка Qt из исходников, экспериментальная и не проверенная на Apple. Windows/Android: конфигурация зеркала через aqt -c, три попытки полной установки, контрольные суммы не отключаются. Android устанавливает также настольный SDK. Добавлен автономный тест CI с имитацией команд; он не подтверждает совместимость реальных CLI. Linux/macOS desktop сохранены. Исходники src и tests идентичны 0.9.8.3.

Локально Release 13/13; mock CI успешно. Сборки санитайзеров прерваны лимитом времени; выполнены доступные бинарники: ASan 4/13, UBSan 4/13, TSan 9/13, все с кодом 0. Qt SDK отсутствует; реальные установки SDK, сборка симулятора, упаковка iOS и удалённые задания не проверены. Журналы в reports; исторические результаты в reports-0.9.8.3 и более ранних каталогах.

## 0.9.8.5
Исключены четыре точных имени служебных таблиц символов iOS; остальные члены проверяются строго. Добавлены хост-модули Shader Tools и Declarative, проверка qsb, доверенные зеркала и повторные запросы контрольных сумм. Android дополнительно проверяет версии 6.11.0–6.11.2 напрямую, даже при устаревшем индексе. Резервная сборка Qt для Windows и Android экспериментальная, не проверена на целевых платформах. Проверки CI используют имитации инструментов. Исходники приложения и тестов не изменены. Фактические результаты локальных проверок в reports/; прерванные проверки не считаются успешными.

### 0.9.8.6 — продолжение
Добавлены SHA-256 инвентаризация резервных SDK Windows/Android, отдельная конфигурация MinGW, установка MSVC runtime, структурный анализ ZIP/PE/ELF/Mach-O, диагностика причин пропуска GL. Проверка пакетов не является полной проверкой транзитивных зависимостей или подписи. Кэш не заменяет проверку происхождения SDK. MinGW и удалённые сборки не проверены локально. Отчёты находятся в reports/. Проверка старого macOS пакета ожидаемо отклоняет прежний Bundle Identifier. Qt SDK локально отсутствует.

## 0.9.8.7 — исправления CI
Удалён setup-android; используется установленный sdkmanager. При его отсутствии задайте переменную репозитория ANDROID_TOOLS_SHA256 с проверенным SHA-256 официального архива commandlinetools-linux-11076708_latest.zip. Добавлена отдельная сборка Qt MinGW и ограничение -submodules для исходных SDK. Кэш симулятора проверяется по SHA-256. Сборки на удалённых платформах не проверены. Проверка исходников Qt по независимому SHA-256, расширенный анализ CFG/транзитивных DLL и полное тестирование санитайзерами остаются незавершёнными. Локально пройдены 13 тестов Release и concurrent_stress отдельно под ASan, UBSan, TSan.

## 0.9.8.8 — экспериментальная инфраструктура

Изолирован PATH MinGW, явно заданы компиляторы и добавлена диагностика qsb после установки SDK. Причина конфликта DLL не подтверждена; удалённая сборка необходима. Добавлены Android manifest, иконка, версия 90808, цели Release APK/AAB, публикация по одному файлу каждого формата и проверка ARM64 ELF. Подпись проверяется apksigner, но отсутствие ключа разработчика не блокирует публикацию тестового артефакта. Не считать его готовым к распространению. Manifest и цели Qt требуют проверки на реальном SDK. Кэши MSVC/Android восстанавливаются также по префиксу, с существующей проверкой содержимого SHA-256. Игровые исходники не изменены.

Локально: GCC Release 13/13; ASan, UBSan, TSan — по одному concurrent stress test; CI mock и Bash/YAML. Qt SDK и удалённые сборки не проверены. Не завершены: iOS Simulator, эмулятор Android, транзитивный анализ DLL/ELF, CFG, полный набор тестов под каждым санитайзером, точная диагностика qsb до окончания сборки Qt. Отчёты 0.9.8.8 находятся в reports/.

## 0.9.8.9 — проверка инфраструктуры
Журнал logs_128232723728.zip подтверждает отсутствие android source directory на runner и выбор android-36-ext19. Исходный ZIP 0.9.8.8 содержит оба ресурса. Проверка Git и CMake теперь останавливает сборку заранее; при импорте проекта обязательно выполнить `git add -f android/AndroidManifest.xml android/res/drawable/sokoban.png` и commit. API 35 задан в конфигурации. MinGW использует MSYS2 MINGW64, динамические пути и пробную компиляцию. Ключи восстановления SDK сохранены. Версия Android 90809. Исходники src не изменены.
Локально: GCC Release 13/13, отдельный stress_test под ASan/UBSan/TSan — код 0; CI mock tests, Bash и YAML успешно. Отчёты reports/0.9.8.9. Полные санитайзерные наборы не запускались. Qt SDK, Windows, Android и Apple сборки не проверены локально. Исправление qsb и APK/AAB требует CI; расширенные CFG/транзитивные зависимости, эмулятор и iOS Simulator остаются открытыми.

## 0.9.8.10 — упаковка и контроль зависимостей

- Рекурсивный анализ PE64 импортов и delay-load, копирование недостающих DLL из каталога компилятора MinGW при CMake install/CPack. Проверка системных DLL на Windows. Не анализируются динамические LoadLibrary и экспортные forwarder; системный список ограничен. Старый пакет MinGW воспроизводит пять отсутствующих DLL. Новые DLL не поставляются в исходном ZIP: их должен добавить Windows CI.
- MSVC: проверка флагов CFG, размера Load Configuration, адреса и количества записей, сортировки, уникальности и отображения RVA. Старый пакет: 200 записей, 37 проверенных PE. Не доказана полнота инструментирования.
- GNU debuglink: проверка имени и CRC32 через objcopy, положительный и отрицательный тесты. Старые пакеты MinGW/Linux прошли проверку.
- Windows smoke: отдельный runner без установки Qt, PATH ограничен системными каталогами, запуск на 8 секунд. Это не чистая виртуальная машина и не проверка игрового процесса.
- Android: staging ресурсов в build/android-package, API 35, версия 90810, выбор ровно одного release APK и AAB, проверка apksigner/jarsigner с диагностикой. Неподписанные пакеты не считаются готовыми к распространению. Скрипт smoke для уже запущенного ARM64 устройства/эмулятора; CI эмулятор не настроен. Реальная сборка APK/AAB не проверена.
- iOS: fallback при ошибке установки SDK, диагностика qsb и host tools. Проблема balsam окончательно не устранена. iOS device остаётся неподписанным.
- macOS: отдельная конфигурация Intel и сборка universal при наличии двух архитектур в Qt SDK. Наличие runner и SDK, развёртывание всех универсальных зависимостей не подтверждены. Проверка codesign диагностическая. Windows Authenticode также диагностический, ключи не предоставлены.
- Ключи кэшей MSVC/Android и их скрипты сохранены. Кэш симулятора изменится из-за обновления скрипта. CMake/qmake/CPack сохранены, автоматическое дополнение DLL относится к CMake/CPack.
- Локально Qt 6.11 отсутствует. Платформенные задания GitHub Actions не запускались. Отчёты реальных тестов находятся в reports/0.9.8.10. Исходники игрового движка идентичны 0.9.8.9.
release=0
address=0
undefined=0
thread=0

## 0.9.8.11 — исправления инфраструктуры

По журналу logs_128434962352.zip: ошибка Authenticode связана с загрузкой Microsoft.PowerShell.Security; Android — с drawable/1 и выбором android-36-ext19; Universal — с порядком lipo; iOS Simulator — с balsam.

Изменения: явное копирование двух Android-ресурсов в очищенный staging, отдельное представление SDK с единственной платформой android-35, абсолютный путь Windows PowerShell и диагностика недоступной проверки подписи без блокирования публикации, fail-fast=false для Windows Smoke, исправленный lipo и проверка всех Mach-O универсального пакета, ad-hoc подпись после deploy, экспериментальное исключение qtquick3d из сборки симулятора. Ключи кэшей Windows/Android сохранены; кэш симулятора изменится. Ad-hoc не заменяет подпись Developer ID и notarization.

Локально GCC Release, ASan, UBSan, TSan: по 13/13, всего 52/52. Первоначальная параллельная сборка санитайзеров прервана по тайм-ауту, затем успешно продолжена; журналы сохранены в reports/0.9.8.11. CI mock и package-tools выполнены. Qt/Windows/macOS/iOS/Android не собирались в этой среде; исправления платформ требуют нового CI. Проверка Authenticode диагностическая, не подтверждает наличие подписи. Smoke на отдельном runner не равнозначен чистой виртуальной машине. Исключение Quick3D и SDK view экспериментальны, совместимость с Qt 6.11 не подтверждена.

## 0.9.8.12
Android: compileSdk 36, targetSdk 35, прежний minSdk. SDK view ограничен API 36. macOS: подпись вложенного кода до внешнего приложения, упаковка и извлечение через ditto с сохранением ссылок; Universal использует тот же путь. Windows: SignTool вместо PowerShell, результат подписи диагностический. iOS Simulator: CI boot/install/launch и проверка процесса. Кэши проверяются до сетевой установки, несовпадения перечисляются без ослабления SHA256; ключи изменились из-за обновления проверяющего скрипта, предусмотрены restore-keys. Старые кэши принимаются только при точном совпадении манифеста.
Локально: 52/52 автономных теста GCC/ASan/UBSan/TSan, CI mock и package tools, тест повреждения кэша. Исходники src идентичны 0.9.8.11. Qt SDK отсутствует: платформенные сборки, подписи, APK/AAB, Universal и запуск симулятора требуют нового CI. Подпись ad hoc не является Developer ID. Первоначальная параллельная сборка прервана тайм-аутом, затем завершена по отдельности. Отчёты reports/0.9.8.12.
