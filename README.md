# 🐾 CatGroupMeow Kernel — Samsung Galaxy S8 (Exynos 8895)

<div align="center">

![Kernel Version](https://img.shields.io/badge/version-3.7.12--catgroupmeow--v3.7.12-blue?style=for-the-badge)
![Arch](https://img.shields.io/badge/arch-ARM64%20(exynos8895)-orange?style=for-the-badge)
![GPU](https://img.shields.io/badge/GPU-Mali--G71-purple?style=for-the-badge)
![License](https://img.shields.io/badge/license-GPLv2-green?style=for-the-badge)
![Repo Status](https://img.shields.io/badge/sources-docs%20only%20(not%20uploaded)-yellow?style=for-the-badge)

**Документация репозитория ядра для Samsung Galaxy S8 (SM-G950F / `dreamlte`, Exynos 8895, Mali-G71)**

</div>

---

## ⚠️ Важно о текущем состоянии репозитория

На текущий момент (`2026-12-26`) репозиторий [`catgroupmeowoffical/kernel`](https://github.com/catgroupmeowoffical/kernel) является **приватным** (не форком) и содержит **только 2 файла**:

- `README.md` (ранее содержал оригинальный `README` от upstream **Linux kernel release 4.x**)
- `LICENSE` (оригинальный текст **GNU GPL v2** с преамбулой Линуса Торвальдса)

Исходный код ядра (`Makefile`, `arch/arm64/`, `drivers/`, `init/Kconfig`, `defconfig`, `patches/`, `SECURITY*`, `MAINTAINERS`) **в репозиторий пока не загружен**, поэтому проверка Makefiles, модулей `.ko`, патчей и `defconfig` по файлам репозитория невозможна до публикации исходников.

### Почему указана версия `3.7.12-catgroupmeow-v3.7.12`?

| Проверка | Результат |
|----------|-----------|
| `cdn.kernel.org` — `linux-3.7.10.tar.xz` | **HTTP 200** (последний официальный релиз ветки 3.7.x, февраль 2013) |
| `cdn.kernel.org` — `linux-3.7.11.tar.xz` / `3.7.12` | **HTTP 404** (в upstream Linux версии 3.7.12 не существовало) |
| Оригинальный `README.md` в этом репо | `Linux kernel release 4.x <http://kernel.org/>` |
| `cdn.kernel.org` — `linux-4.4.111.tar.xz` | **HTTP 200** (база ядра **Linux 4.4 LTS**, которая реально используется на Exynos 8895 / Galaxy S8) |

> **Вывод:** строка `3.7.12-catgroupmeow-v3.7.12` — скорее всего кастомный тег/версия сборки (`LOCALVERSION`), либо изменённый вывод `uname -r`, а реальная база ядра для Samsung Galaxy S8 (Exynos 8895) — **Linux 4.4.x**. Точную версию можно проверить прямо на телефоне:
> ```bash
> adb shell cat /proc/version
> ```

---

## 📋 Возможности (паспорт и статус проверки)

| Категория | Описание | Статус в репозитории |
|-----------|----------|----------------------|
| **Устройство** | Samsung Galaxy S8 (`exynos8895`, ARM64, Mali-G71) | Заявлено автором (подтверждается работой Mali-G71 `v1.r16p0-01rel0` на Android 14 SDK 34) |
| **База ядра** | В оригинальном `README.md` — `Linux kernel release 4.x` (типично для S8: `4.4.x`) | Требует загрузки исходников |
| **Мультизадачность и VM** | Настоящая многозадачность, виртуальная память, COW, IPv4/IPv6 | Указано в оригинальном upstream `README` |
| **KernelSU / root** | Поддержка модулей KernelSU (включая HID-гаджеты) | Исходники/патчи не загружены; проверить на устройстве |
| **USB HID Gadget** | Требуются `CONFIG_USB_CONFIGFS=y` и `CONFIG_USB_CONFIGFS_F_HID=y` | `defconfig` не загружен; проверить через `/proc/config.gz` |
| **Модули (`.ko`) / Makefiles** | Сборка драйверов и внешних модулей | Файлы `Makefile` отсутствуют в репо |
| **Безопасность** | Файл `SECURITY*` отсутствует; в оригинальном `README` указан стандартный порядок отчётов об Oops/`CONFIG_KALLSYMS` | Требуется загрузка дерева ядра |

---

## 🐛 История коммитов и выявленные расхождения

| Коммит / Пункт | Тип | Описание |
|----------------|-----|----------|
| `db9a3a5` | `init` | `Initial commit`: добавлен `LICENSE` (шаблон Apache 2.0) и заглушка `README.md` (`# kernel`) |
| `f39918f` | `license` | `Update LICENSE`: Apache 2.0 заменён на **GNU GPL v2** с примечанием Линуса Торвальдса (копия `COPYING` из Linux) |
| `0d8bc5b` | `docs` | `Update README.md`: вставлен оригинальный `README` от upstream **Linux 4.x** (+403/−1 строки) |
| `6388562` | `empty` | `Update README.md`: пустой коммит (0 изменённых файлов) |
| **Расхождение версий** | `info` | В названии указана `3.7.12` (не существует на `kernel.org`), а в `README.md` — `Linux kernel release 4.x` (Galaxy S8 использует `4.4.x`) |
| **Отсутствие исходников** | `gap` | Нет дерева исходников, `Makefile`, `defconfig`, `patches/`, `MAINTAINERS`, `SECURITY*` и релизов (GitHub Releases пусты) |

---

## 📱 Поддержка Android

Поскольку `defconfig` в репозитории отсутствует, ниже приведено сравнение **теоретического Linux 3.7.x** и **реальной платформы S8 (Linux 4.4.x)**, а также инструкция проверки нужных флагов на самом телефоне.

| Версия Android | На гипотетическом Linux 3.7.x | На реальном Exynos 8895 (Linux 4.4.x) | Примечание |
|----------------|-------------------------------|----------------------------------------|------------|
| **Android 7.0 / 7.1 (Nougat)** | ❌ Нет (на S8 с завода 7.0 шёл с 4.4) | ✅ Да | Родная версия Samsung Galaxy S8 |
| **Android 8.0 / 8.1 (Oreo)** | ❌ Нет | ✅ Да | Официальное обновление Samsung |
| **Android 9.0 (Pie)** | ❌ Нет | ✅ Да | Последний официальный One UI 1.0 |
| **Android 10–13 (кастомные ROM)** | ❌ Нет | ⚠️ Неофициально (кастомные порты) | Treble/GSI на Exynos 8895 требует ядро 4.4+ и бэкпорты |
| **Android 14 (SDK 34, кастом)** | ❌ Нет | ⚠️ Неофициально (кастом, используется на устройстве) | Полный GKI/современные требования рассчитаны на 4.14+/4.19+/5.4+, часть функций бэкпортируется |

### Проверка опций ядра прямо на телефоне

Подключите телефон и выполните (нужен root или доступ к `/proc/config.gz`):

```bash
adb shell "su -c 'uname -a; cat /proc/version'"
adb shell "su -c 'zcat /proc/config.gz | grep -E \"^(CONFIG_ANDROID|CONFIG_ANDROID_BINDER|CONFIG_ASHMEM|CONFIG_USB_CONFIGFS|CONFIG_USB_CONFIGFS_F_HID|CONFIG_USB_F_HID|CONFIG_HID)=\"'"
```

| Флаг `Kconfig` | Зачем нужен |
|----------------|-------------|
| `CONFIG_ANDROID` | Базовая подсистема Android |
| `CONFIG_ANDROID_BINDER_IPC` | Межпроцессное взаимодействие (Binder) |
| `CONFIG_ASHMEM` | Анонимная разделяемая память Android (на новых ядрах заменяется `memfd`) |
| `CONFIG_USB_CONFIGFS` | Современный интерфейс USB Gadget через `configfs` (нужен для HID-модулей) |
| `CONFIG_USB_CONFIGFS_F_HID` | Функция USB HID (клавиатура/мышь) для `configfs` → создаёт `/dev/hidg*` |

> **Если `zcat /proc/config.gz` недоступен**, проверьте `ls /config/usb_gadget/` и `ls /sys/kernel/config/usb_gadget/`.

---

## ⌨️ HID-модули для KernelSU (USB HID Gadget)

Проверенные готовые **KernelSU / Magisk модули** на GitHub (все ссылки проверены, отдают HTTP 200 на `2026-12-26`).  
**Требование для всех модулей:** в ядре должны быть включены `CONFIG_USB_CONFIGFS=y` и `CONFIG_USB_CONFIGFS_F_HID=y` (или модуль `usb_f_hid.ko`).

| Модуль | Версия / Дата | Что умеет | Прямая ссылка ZIP |
|--------|---------------|-----------|-------------------|
| **[ravindu644/USB-Arsenal](https://github.com/ravindu644/USB-Arsenal)** | `v1.8.5` (2026-12-12) | Комбайн: **USB HID (клавиатура/мышь)** + Mass Storage/ISO + USB Tether (NCM/RNDIS). Есть официальный KernelSU-модуль, CLI `usb-arsenal`, SELinux-правило и [отдельный APK](https://github.com/ravindu644/USB-Arsenal/releases/download/v1.8.5/usb-arsenal-v1.8.5-8bbfc5f.apk). | [usb-arsenal-v1.8.5-8bbfc5f.zip](https://github.com/ravindu644/USB-Arsenal/releases/download/v1.8.5/usb-arsenal-v1.8.5-8bbfc5f.zip) |
| **[kelexine/hid-gadget-module](https://github.com/kelexine/hid-gadget-module)** | `v1.38.2` (2026-01-20) | Специализированный **HID-модуль** (статическая сборка `musl`): клавиатура, мышь, медиа-пульт, терминальный UI (`hid-tui`), CLI (`hid-keyboard`, `hid-mouse`, `hid-consumer`), поддержка DuckyScript 3.0. | [hid-gadget-module-v1.38.2.zip](https://github.com/kelexine/hid-gadget-module/releases/download/v1.38.2/hid-gadget-module-v1.38.2.zip) |
| **[ravindu644/Quacky](https://github.com/ravindu644/Quacky)** | `v1.6.0` (2026-12-12) | Компаньон к `/dev/hidg*` / USB-Arsenal: лёгкий язык сценариев для автоматического ввода клавиш (аналог DuckyScript с проверкой синтаксиса и dry-run). | [quacky-v1.6.0-b5ab16a.zip](https://github.com/ravindu644/Quacky/releases/download/v1.6.0/quacky-v1.6.0-b5ab16a.zip) |

### Установка в KernelSU

Через приложение: **KernelSU Manager → Модули → Установить из хранилища → выбрать ZIP → Перезагрузить**.

Или через терминал (root):

```bash
# Пример для USB-Arsenal (после скачивания zip в /sdcard/Download/)
su -c "ksud module install /sdcard/Download/usb-arsenal-v1.8.5-8bbfc5f.zip"
su -c "reboot"

# После перезагрузки — проверить готовность ядра:
su -c "usb-arsenal check"
```

Для `hid-gadget-module`:

```bash
su -c "ksud module install /sdcard/Download/hid-gadget-module-v1.38.2.zip"
su -c "reboot"

# После перезагрузки:
su -c "hid-setup"   # если гаджет не поднялся сам
su -c "hid-tui"     # запуск терминального контроллера
```

### Запасной вариант вручную через `configfs` (без модуля)

Если в ядре включены `CONFIG_USB_CONFIGFS=y` и `CONFIG_USB_CONFIGFS_F_HID=y`, но модуль не нужен или не срабатывает, HID-клавиатуру можно создать напрямую:

```bash
# Выполнять с root (при переключении UDC отключится ADB по USB!)
G=/config/usb_gadget/g1
mkdir -p "$G/functions/hid.usb0"
echo 1 > "$G/functions/hid.usb0/protocol"      # 1 = keyboard
echo 1 > "$G/functions/hid.usb0/subclass"      # 1 = boot interface
echo 8 > "$G/functions/hid.usb0/report_length"
# report_desc (стандартный дескриптор 8-байтной boot-клавиатуры) записывается в report_desc
ln -s "$G/functions/hid.usb0" "$G/configs/b.1/"
# Перепривязка UDC (имя взять из: ls /sys/class/udc)
UDC=$(ls /sys/class/udc | head -n1)
echo "" > "$G/UDC"
echo "$UDC" > "$G/UDC"
ls -l /dev/hidg*
```

> ⚠️ **Важно:** если `mkdir "$G/functions/hid.usb0"` возвращает ошибку `No such file or directory` / `Invalid argument`, значит в ядре отключён `CONFIG_USB_CONFIGFS_F_HID` — тогда потребуется пересборка ядра с включённой опцией (и, при необходимости, патчами `f_hid` из [`ravindu644/USB-Arsenal/kernel-patches`](https://github.com/ravindu644/USB-Arsenal/tree/main/kernel-patches)).

---

## 🛠️ Установка и сборка (когда исходники будут загружены)

> В текущем состоянии репо исходников нет. Шаблон для будущей сборки ARM64 (Exynos 8895):

```bash
git clone https://github.com/catgroupmeowoffical/kernel.git
cd kernel

# Конфигурация (заменить имя defconfig на реальный из arch/arm64/configs/)
export ARCH=arm64
export SUBARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
make O=out mrproper
make O=out <exynos8895_defconfig>

# При необходимости включить HID-гаджет перед сборкой:
#   CONFIG_USB_CONFIGFS=y
#   CONFIG_USB_CONFIGFS_F_HID=y
make O=out menuconfig

# Сборка
make O=out -j$(nproc)
```

Перед прошивкой всегда делайте **резервную копию `boot.img`** через TWRP/OrangeFox.

---

## 📄 License

Репозиторий распространяется под лицензией **GNU General Public License v2.0 (GPLv2)** — см. файл [`LICENSE`](./LICENSE).  
Как указано в преамбуле Линуса Торвальдса, для ядра Linux действительна исключительно версия **GPL v2** (не v3).

---

## 👤 Автор

- **Maintainer:** [`catgroupmeowoffical`](https://github.com/catgroupmeowoffical) (`jaroslav@catgroupmeow.xyz`)
- **Целевое устройство:** Samsung Galaxy S8 (Exynos 8895 / Mali-G71)
- **Репозиторий:** [`catgroupmeowoffical/kernel`](https://github.com/catgroupmeowoffical/kernel)
