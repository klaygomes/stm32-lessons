# Coverage: chapter 09

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 93 | Chapter 9 is called "Introduction to the STM32 firmware library" | kept | Chapter title |
| 93 | Recap: earlier chapters showed how to light the board's LEDs by writing registers. That way of working does not suit most people | kept | Opening |
| 93 | Problem with registers: STM32 is a very large chip with far too many registers. Driving many peripherals means a lot of time looking up register details | kept | Opening |
| 93 | Problem with registers: a finished program is very troublesome to change to another port or peripheral, mistakes are easy, and portability is poor | kept | The same job, twice |
| 93 | Answer: ST released a firmware library that wraps the control of all the STM32's peripheral registers and offers API functions. The user only has to learn to use these functions | kept | Opening |
| 93 | Purpose of the chapter: introduce the library, as groundwork for creating a library-function project template later | moved | 10: that chapter builds the project |
| 93 | Reading to refer to: "STM32F1xx Reference Manual (Chinese)", "The Definitive Guide to the Cortex-M3", and "STM32 Firmware Library User Manual (Chinese translation)" | dropped | Two of the three are Chinese translations; the source itself is our reference |
| 93 | Chapter map: 9.1 the CMSIS standard, 9.2 library folders and files, 9.3 using the library help document | dropped | The sidebar shows the sections |
| 94 | CMSIS stands for Cortex Microcontroller Software Interface Standard: ARM's software interface standard for Cortex microcontrollers | kept | Speaking the same language |
| 94 | Why it exists: many chip makers besides ST build chips on Cortex cores. ARM and these makers set up CMSIS to solve software compatibility between their chips | kept | Speaking the same language |
| 94 | A block diagram of an application built on CMSIS is used to show why the standard matters | kept | Speaking the same language, layer picture |
| 94 | Figure (ST drawing ai15990), layout: four levels labelled top to bottom User, Real-time operating system, CMSIS, Microcontroller. A red frame highlights the CMSIS level | kept | Speaking the same language, layer picture, without the operating system level |
| 94 | Figure, top two levels: one box "Application code" (User). Below it, one frame holding two boxes, "Real-time kernel" and "Middleware" (Real-time operating system level) | dropped | The kernel and middleware are not used in this chapter |
| 94 | Figure, CMSIS level: three boxes "Core peripheral functions", "Middleware functions" and "Device peripheral functions", all sitting on one wide box "Peripheral register and interrupt vector definition layer" | dropped | Our layer picture has one CMSIS layer; the parts inside it mean nothing to a beginner yet |
| 94 | Figure, Microcontroller level: five boxes "Cortex CPU", "SysTick (real-time kernel timer)", "NVIC (nested vectored interrupt controller)", "Debug/trace interface", "Other peripherals" | dropped | The chip is one layer in our picture |
| 94 | Figure, arrows from Application code (five): to the register and vector layer, to Core peripheral functions, to Real-time kernel, to Middleware, to Device peripheral functions | dropped | Our layer picture has one CMSIS layer; the parts inside it mean nothing to a beginner yet |
| 94 | Figure, other arrows: Real-time kernel to Core peripheral functions; Middleware to Middleware functions; register and vector layer down to each of the five microcontroller boxes (five arrows) | dropped | Our layer picture has one CMSIS layer; the parts inside it mean nothing to a beginner yet |
| 94 | Reading the figure: CMSIS is the middle layer. Upward it gives the user program and the real-time OS the function interfaces they need; downward it handles communication with the core and other peripherals | kept | Speaking the same language, layer picture |
| 94 | Without CMSIS each Cortex chip maker would design library functions in its own style. CMSIS forces them all to design to the standard | kept | Speaking the same language |
| 94 | The CMSIS core layer is divided into 3 basic function layers | dropped | Our layer picture has one CMSIS layer; the parts inside it mean nothing to a beginner yet |
| 94 | Layer 1, core peripheral access layer: access provided by ARM; defines the addresses of the processor's internal registers and the functions that use them | kept | Who includes whom, file map, core_cm3.h |
| 94 | Layer 2, middleware access layer: defines a common API for reaching middleware. Provided by ARM; chip makers update it as needed | dropped | Middleware is not used in this chapter |
| 95 | Layer 3, peripheral access layer: defines hardware register addresses and peripheral access functions. ST's library driver files (stm32f10x_gpio.c and others) belong here | kept | Speaking the same language, layer picture, and Who includes whom, file map |
| 95 | In short, CMSIS unifies the function names in chip makers' firmware libraries | kept | Corrected in Speaking the same language and What we changed |
| 95 | Example: system initialisation is called SystemInit. CMSIS forces every maker of Cortex chips to use exactly this name for it; it cannot be changed | kept | Speaking the same language |
| 95 | Example: the GPIO output function GPIO_SetBits; its name also may not be chosen freely | dropped | Wrong, see errata; explained in What we changed |
| 95 | Tip: for more on CMSIS, search online (Baidu); the guide explains no further | dropped | The chapter says what is needed |
| 95 | ST designed a STM32F10x firmware library following CMSIS | kept | Opening |
| 95 | Getting it: download from ST's website, or use the copy on the guide's disc in "\8--STM32 相关资料\STM32 最新固件库 v3.5" (STM32 related material, latest firmware library v3.5; path printed in red). The version supplied is V3.5 | kept | Getting your copy: with git from a copy on GitHub, or from the ST website; no disc |
| 95 | Figure: the top level of the downloaded package: folders _htmresc, Libraries, Project, Utilities; files Release_Notes (web page, not described in the text) and stm32f10x_stdperiph_lib_um (help file) | kept | Getting your copy, folder list, without the release notes |
| 95 | Folder _htmresc: holds ST's logo images. Can be ignored | kept | Getting your copy, folder list |
| 95 | Folder Libraries: has two subfolders, CMSIS and STM32F10x_StdPeriph_Driver | kept | Getting your copy, folder list |
| 95 | Folder Libraries\CMSIS: files that follow the CMSIS standard, including the STM32 startup files, the ARM Cortex core files and the peripheral header stm32f10x.h | kept | Getting your copy, folder list |
| 95 | Folder Libraries\STM32F10x_StdPeriph_Driver: the STM32 peripheral driver files | kept | Getting your copy, folder list |
| 95 | Folder inc (inside the driver folder): the peripheral header files | kept | Getting your copy, folder list |
| 95 | Folder src (inside the driver folder): the peripheral source files | kept | Getting your copy, folder list |
| 95 | Tip: a source file's name tells you its job. stm32f10x_gpio.c holds the functions that work on the GPIO registers; call them to use GPIO | kept | Who includes whom |
| 96 | Warning: when you call functions from a driver file, remember to add the matching header, for example stm32f10x_gpio.h | kept | Who includes whom, file map, stm32f10x_gpio.h |
| 96 | The files in the driver folder are used heavily later, when the library template is made | moved | 10: that chapter copies the files |
| 96 | Folder Project: has 2 subfolders | kept | Getting your copy, folder list |
| 96 | Folder STM32F10x_StdPeriph_Examples: ST's example programs for driving the peripherals. Borrow from them to build your own drivers quickly | kept | Getting your copy, folder list |
| 96 | Tip: read the examples when you have time; the programming ideas in them are helpful | kept | Getting your copy, folder list |
| 96 | Folder STM32F10x_StdPeriph_Templates (name as printed here): ST's official library project template. A few of its files get copied when making our own template later | kept | Getting your copy, folder list; files are copied in 10 |
| 96 | Folder Utilities: some source files for ST's official evaluation boards. Not needed here | kept | Getting your copy, folder list |
| 96 | File stm32f10x_stdperiph_lib_um.chm: the library's help document, opened by double clicking. Very helpful for learning the library functions | kept | Getting your copy and How to look things up |
| 96 | Tip: the help file is English only, but the English is easy. Look up unknown words with a translator such as Baidu Translate | dropped | Our readers read English |
| 96 | A diagram shows how the library files relate to each other, before each file is described | kept | Who includes whom, file map |
| 96 | Figure, layout: three bands split by two dashed lines. Top: application and device files. Middle: driver files (misc, ppp and rcc files shaded blue). Bottom: one box "STM32 microcontroller", with no arrows | dropped | We colour the files by who wrote them instead |
| 96 | Figure, top band boxes: Application.c, stm32f10x_it.c, stm32f10x_it.h, stm32f10x.h (centre), and a dotted frame "Provided by ARM" holding core_m3.h, system_stm32.h and system_stm32.c (names as drawn) | kept | Who includes whom, file map, with the real file names |
| 96 | Figure, middle band boxes: stm32f10x_conf.h, misc.c, misc.h, stm32f10x_ppp.c, stm32f10x_ppp.h, stm32f10x_rcc.h | kept | Who includes whom, file map, the conf and gpio files; misc moves to 17, rcc is only named in the text |
| 96 | Figure, top band arrows (each points from a file to the one that uses it): stm32f10x.h to Application.c; core_m3.h to stm32f10x.h; system_stm32.h to stm32f10x.h; system_stm32.h to system_stm32.c; stm32f10x.h to stm32f10x_it.h; stm32f10x_it.h to stm32f10x_it.c | kept | Who includes whom, file map; the interrupt files are in the text |
| 96 | Figure, arrows between the top and middle bands: stm32f10x.h down to misc.h and to stm32f10x_ppp.h; stm32f10x_conf.h up to stm32f10x.h | kept | Who includes whom, file map, simplified: the conf file leads to the gpio file |
| 96 | Figure, middle band arrows: misc.h to misc.c; misc.h to stm32f10x_conf.h; stm32f10x_ppp.h to stm32f10x_conf.h; stm32f10x_ppp.h to stm32f10x_ppp.c; dashed arrow marked (*) from stm32f10x_rcc.h to stm32f10x_ppp.c (the mark is not explained) | kept | Who includes whom, file map, only the gpio pair; misc moves to 17 |
| 96 | File core_cm3.h, location: "Libraries\CMSIS\CM3\CoreSupport" inside the library, which shows it is a CMSIS file | kept | Who includes whom, file map |
| 97 | File core_cm3.h, job: the interface for getting into the M3 core; a CMSIS core file supplied by ARM. It is the same for all M3 chips and we do not need to change it | kept | Who includes whom, file map, core_cm3.h |
| 97 | Location of stm32f10x.h, system_stm32f10x.h and system_stm32f10x.c: "Libraries\CMSIS\CM3\DeviceSupport\ST\STM32F10x" | kept | Who includes whom, file map |
| 97 | File system_stm32f10x.h: system header of the on-chip peripheral access layer. Mainly declares the functions that set up the system and bus clocks | dropped | The map shows the source file, where SystemInit lives |
| 97 | File system_stm32f10x.c: the matching source file. It holds the very important SystemInit() (the text says "declaration"), called at every system startup to set the system and bus clocks | kept | Who includes whom, file map, system_stm32f10x.c |
| 97 | File stm32f10x.h: the STM32F10x header, like reg51.h on 8051 microcontrollers. Almost every STM32F10x program includes it, so it is very important | kept | Who includes whom, file map, stm32f10x.h; compared with our own registers.h, not with the 8051 |
| 97 | File stm32f10x.h, contents: wraps the STM32's bus, memory and peripheral registers, plus some clock definitions and interrupt definitions | kept | Who includes whom, file map, stm32f10x.h |
| 97 | File stm32f10x_ppp.c: the driver source of a peripheral (ppp stands for its name), for example stm32f10x_gpio.c. It wraps the low-level GPIO work and gives us API functions | kept | Who includes whom, file map and Who includes whom |
| 97 | File stm32f10x_ppp.h: the matching header | kept | Who includes whom, file map and Who includes whom |
| 97 | Files stm32f10x_rcc.c, misc.c and misc.h are also mentioned; all these driver files are in "Libraries\STM32F10x_StdPeriph_Driver" (the text gives no job for rcc or misc) | moved | 17: misc belongs to interrupts; rcc is named in Who includes whom |
| 97 | File stm32f10x_it.c: for interrupt functions. They can also go in other project files, so this one is rarely touched | kept | Who includes whom |
| 97 | File stm32f10x_it.h: the header of stm32f10x_it.c | dropped | Goes with stm32f10x_it.c, which the text covers |
| 97 | File stm32f10x_conf.h: configuration file that trims the list of peripheral headers used. Using GPIO needs stm32f10x_gpio.h; if GPIO is not used its include can be commented out | kept | Who includes whom, file map, stm32f10x_conf.h |
| 97 | Tip: normally we leave stm32f10x_conf.h alone, because an unused peripheral can simply not be called in the project | kept | Who includes whom, file map, stm32f10x_conf.h |
| 97 | Location of stm32f10x_it.c, stm32f10x_it.h and stm32f10x_conf.h: "Project\STM32F10x_StdPeriph_Template" | kept | Who includes whom, text and file map |
| 97 | File Application.c: the user's own application code. Name it as you like; usually main.c, holding the main function | kept | Who includes whom, file map, main.c |
| 97 | Warning: the files above are not enough for a project. The STM32 startup file must also be added, or the system will not start | kept | Who includes whom |
| 97-98 | The library supplies many startup files; choose by the chip. The board has a high-density STM32F1, so use startup_stm32f10x_hd.s | kept | Who includes whom |
| 98 | Location of startup_stm32f10x_hd.s: "Libraries\CMSIS\CM3\DeviceSupport\ST\STM32F10x\startup\arm" | dropped | That one is for Keil; we keep our own startup file |
| 98 | Why the help document: when writing with the library you will meet functions whose meaning and use you do not know. ST provides a document explaining them | kept | How to look things up |
| 98 | Tip: it is in English, but the explanations are fairly simple with a limited set of technical words; after looking them up a few times you will know them | dropped | Our readers read English |
| 98 | The document is stm32f10x_stdperiph_lib_um.chm, mentioned earlier with the folders, and opens directly | kept | How to look things up |
| 98 | Figure: the help window titled "STM32F10x Standard Peripherals Firmware Library". Left contents tree: main title, Related Pages, Modules, Data Structures, Data Structure Index, Data Fields, File List, Directories, Globals. Right: tabs Main Page, Related Pages, Modules, Data Structures, Files, Directories, a heading, an ST promotional picture, "Copyright 2011 STMicroelectronics", ST logo and an introduction: device drivers for all standard peripherals of the STM32 value line, connectivity line, XL, high, medium and low density devices | dropped | The window explains itself, and it only opens on Windows |
| 98 | There are too many functions to memorise, so the help file is essential and you must learn to find functions in it | kept | How to look things up |
| 98 | All the library functions we use are under one list in the contents tree, shown in the next figure | kept | How to look things up |
| 99 | Figure: contents tree opened at Modules, then STM32F10x_StdPeriph_Driver (both boxed in red), showing a boxed list: MISC, ADC, BKP, CAN, CEC, CRC, DAC, DBGMCU, DMA, EXTI, FLASH, FSMC, GPIO, I2C, IWDG, PWR, RCC, RTC, SDIO, SPI, TIM, USART, WWDG. Modules also has CMSIS, the Examples, the Template and Utilities | kept | How to look things up, as a path to click through |
| 99 | To find a peripheral's functions, just find the peripheral's name in that list | kept | How to look things up |
| 99 | Example: for GPIO, scroll down to GPIO; all its functions are under its Functions list (the text calls it "IO Functions") | kept | How to look things up |
| 100 | Figure: GPIO opened, showing GPIO_Exported_Types, GPIO_Exported_Constants, GPIO_Exported_Macros, GPIO_Exported_Functions, then Functions. Red boxes on the driver folder, GPIO and the functions list | kept | How to look things up, as a path to click through |
| 100 | Figure, function names visible: GPIO_AFIODeInit, GPIO_DeInit, GPIO_ETH_MediaInterfaceConfig (cut off), GPIO_EventOutputCmd, GPIO_EventOutputConfig, GPIO_EXTILineConfig, GPIO_Init, GPIO_PinLockConfig, GPIO_PinRemapConfig, GPIO_ReadInputData, GPIO_ReadInputDataBit, GPIO_ReadOutputData | dropped | The reader sees them in the list |
| 100 | To read about GPIO_Init, click its name in the list | kept | How to look things up |
| 100 | A function's page gives its prototype, a short description, its parameters, its return value and more | kept | How to look things up, shown on GPIO_ResetBits |
| 100 | Figure, GPIO_Init page, prototype (boxed): void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct) | moved | 11: the first program that calls GPIO_Init; also looked up in Your turn |
| 100 | Figure, description and parameters (boxed): "Initializes the GPIOx peripheral according to the specified parameters in the GPIO_InitStruct." GPIOx: x can be A to G, selects the GPIO port. GPIO_InitStruct: pointer to a GPIO_InitTypeDef structure with the configuration. Return values: None | moved | 11: the first program that calls GPIO_Init; also looked up in Your turn |
| 100 | Figure, below the box: "Definition at line 173 of file stm32f10x_gpio.c", a "References" list of what the function uses, and a "Referenced by" list of what calls it, all as links. The next entry, GPIO_PinLockConfig, "Locks GPIO Pins configuration registers", starts underneath | dropped | A detail of the help file |
| 100 | Second way: look functions up in the library source code, since the help file is generated from it. This is very simple and is shown later when the project template is made | kept | How to look things up |
| 100-101 | If English is a problem, use "STM32 Firmware Library User Manual (Chinese translation)", a translation of the library manual | dropped | Our readers read English |
| 101 | Warning (red): the translation lacks some functions and may differ in places from the real library. Most is the same, so it is still useful, and the guide will use it often later | dropped | Our readers read English |
| 101 | Homework: use the library help file to look up GPIO_Init, GPIO_SetBits and GPIO_RestBits (spelled so in the original), and learn what each does and how to use it | kept | Your turn; ResetBits is shown in How to look things up |
