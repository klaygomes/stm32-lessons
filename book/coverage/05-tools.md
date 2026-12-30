# Coverage: chapter 05

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 46 | Chapter 5 is called "Installing the Keil5 software". Purpose: end up with a working development tool on the computer, as groundwork for writing programs in later chapters | kept | Opening |
| 46 | Chapter map: 5.1 getting Keil5, 5.2 installing Keil5, 5.3 installing the STM32 chip package | dropped | The sidebar shows the sections |
| 47 | Before installing you need the installer. Ways to get it: search Baidu for "Keil5 download" (many sources), or download from Keil's official site, https://www.keil.com/download/product/ | kept | Install them, with package managers instead of a download page |
| 47 | Figure, Keil "Download Products" web page: MDK-ARM boxed in red (the product for Cortex and ARM chips; shown as version 5.20, May 2016), beside C51 (8051 chips), C251 (80251) and C166. Purpose: pick the ARM edition | kept | Install them, with package managers instead of a download page |
| 47 | The guide's own materials already include a download link, in folder "\5--开发工具\1-KEIL5软件" (development tools, Keil5 software), which saves searching | kept | Install them, with package managers instead of a download page |
| 47 | Version tip: the guide uses Keil5 5.28. Upgrade to newer versions only if you choose to; no need to chase the latest, a tool you are used to is enough. Purpose: match the book's version | kept | Say hello to each of them |
| 47 | Figure: the downloaded package holds three files: Keil.STM32F1xx_DFP.1.0.5.pack, keygen.zip and MDK528.EXE | dropped | Files of the Keil package |
| 47 | The .pack file (version 1.0.5) is the STM32F1xx chip package. It must be installed in Keil5 for STM32F1xx work, otherwise the chip type cannot be selected. Purpose: teaches the tool about our chip | kept | Let the compiler show off: the -mcpu option does this job |
| 47 | keygen.zip is a licence cracking tool. The guide's stated reason: without cracking, Keil5 only builds very small programs (it says 2K). Underlying need: a toolchain with no program size limit | dropped | A license cracking tool; What we changed says so |
| 47 | The guide says the system wrongly takes the cracking tool for a virus, so it is shipped compressed | dropped | A license cracking tool; What we changed says so |
| 47 | MDK528.EXE is the Keil5 (MDK-ARM) installer: the editor, compiler and debugger environment | kept | Four tools, one job |
| 47-48 | Install step 1: double-click MDK528.exe, then click Next on the welcome screen. Figure: welcome dialog (shows MDK-ARM V5.21a, release 8/2016), Next boxed as 1; its small print advises backing up any earlier installation and closing all Windows programs first | dropped | Clicks inside the Keil installer |
| 48 | Install step 2: tick the box to accept the licence agreement, then Next. Figure: End User Licence Agreement dialog, tick box marked 2, Next marked 3 | dropped | Clicks inside the Keil installer |
| 49 | Install step 3: choose the install folders with Browse: the Core path (the program) and the Pack path (where chip packages go). Usually you choose Core and Pack fills in by itself. Then Next | dropped | Our installers choose the folder themselves |
| 49 | Figure, Folder Selection dialog: Browse buttons (4), Core J:\mdk5 and Pack J:\mdk5\ARM\PACK (5), Next (6); a ticked option to back up old core files | dropped | Our installers choose the folder themselves |
| 49 | Warning (red): the install path must not contain Chinese characters, or many strange errors appear that are very hard to trace. Purpose: keep tool paths plain (ASCII) | kept | Two good habits, for project folders; the installers choose their own |
| 49 | Warning (red): do not install Keil5 in the same folder as Keil4 or Keil for 8051. Purpose: stop separate toolchains from overwriting or mixing with each other | dropped | Only about two versions of Keil |
| 49 | Install step 4: fill in customer information. Type anything in First Name and E-mail (the guide types 11; it says spaces also work). Something is required or Next stays grey. No effect on programming | dropped | Clicks inside the Keil installer |
| 49 | Figure, Customer Information dialog (shows V5.14): First Name (7) and E-mail (8) empty, Last Name and Company already filled with "Microsoft", Next (9) greyed out | dropped | Clicks inside the Keil installer |
| 49-50 | Install step 5: wait while the files are installed. Figure: Setup Status dialog with a progress bar (V5.14) | dropped | Clicks inside the Keil installer |
| 50 | Click Finish. A Pack Installer window then opens to install chip packages. Close it, because the package will be installed by hand next | dropped | Clicks inside the Keil installer |
| 50 | Figure, Pack Installer window: list of packs with Install or Update buttons on the left, chip makers and device counts on the right (STMicroelectronics among them), a download progress line at the bottom. It is Keil's manager for chip support | dropped | Clicks inside the Keil installer |
| 50 | The installation is not really finished yet: unlike Keil4 and earlier, Keil5 needs chip packages installed separately, or the chip type cannot be selected | kept | Let the compiler show off: one option instead of a package per chip |
| 50 | STM32 chip packages are downloaded from Keil's official site. The guide lists series F0/1/2/6/4/7; which one you download and install depends on your chip model | kept | Let the compiler show off: one option instead of a package per chip |
| 50 | Install the supplied STM32F1 package: double-click the .pack file and install it into the same directory as Keil5. Purpose: adds the chip definitions (device list and support files) for our F1 family | kept | Let the compiler show off: one option instead of a package per chip |
| 50 | Figure: the three downloaded files again, with the .pack file boxed in red | dropped | Pictures of Keil files |
| 51 | After this there is a desktop shortcut. Figure: the "Keil uVision5" icon (uVision5 is the name of the program window) | dropped | Pictures of Keil files |
| 51 | Check that the package installed: open Keil5 from the shortcut and look for the STM32F1 series in the device list. Purpose: confirm the tool knows our chip before going further | kept | Say hello to each of them |
| 51 | Figure, "Options for Target" dialog: toolbar button (1), Device tab (2), tree STMicroelectronics > STM32F1 Series with F100, F101, F102, F103, F105, F107 (3); selected device STM32F103ZE, pack Keil.STM32F1xx_DFP.1.0.5, a chip description and a pack web link | dropped | Picture of a Keil dialog |
| 51 | Result: the STM32F1 series appears, so later chapters can select the exact STM32 model and create a project template. Purpose: telling the tool which chip we use | kept | Let the compiler show off |
| 51 | Licence cracking, start (not to be reproduced): after installing, the guide says Keil5 must be cracked. It has the reader open Keil5 as administrator (bold red) and copy a machine identifier from the licence management window | dropped | License cracking; What we changed says so |
| 51 | Figure: the File menu with "License Management..." marked | dropped | License cracking; What we changed says so |
| 52 | Figure, License Management window: customer details entered during setup, the computer identifier boxed, a licence list showing MDK-ARM Professional with an expiry date, and a box for adding a licence code. It contains real-looking codes: do not reuse the image | dropped | License cracking; What we changed says so |
| 52 | Licence cracking, continued (not to be reproduced): unpack the cracking tool from keygen.zip. The antivirus will quarantine it; the guide calls this a false alarm and tells the reader to restore the file. This is unsafe advice | dropped | License cracking; What we changed says so |
| 52-53 | Figures, three Chinese antivirus windows: a "trojan blocked and removed" alert naming the tool, the quarantine list with a restore button, and a confirmation that warns viruses often hide in software, with "add to trusted zone" ticked | dropped | License cracking; What we changed says so |
| 53 | Licence cracking, continued (not to be reproduced): the guide runs the tool as administrator (bold red) to make a fake licence code and adds it in Keil5 | dropped | License cracking; What we changed says so |
| 53 | Figure: the cracking tool's window, showing an identifier and a generated code. Do not reuse the image | dropped | License cracking; What we changed says so |
| 54 | Figure: License Management window reporting that the licence was added, with an expiry date of March 2020 | dropped | License cracking; What we changed says so |
| 54 | Troubleshooting tip for the crack: if it fails, check that both programs were run as administrator (right-click, "Run as administrator"). No other troubleshooting is given in the chapter | dropped | License cracking; What we changed says so |
