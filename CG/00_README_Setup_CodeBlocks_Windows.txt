==============================================================
 CSE-428 Computer Graphics Lab  -  Windows e Code::Blocks setup
 (graphics.h = WinBGIm library, MinGW 32-bit compiler)
==============================================================

Ei folder e Experiment 01 theke 18 porjonto sob code ache.
Prottek file er name e experiment number ar title deya ache, ar
file er prothom line e full experiment name comment hishabe lekha ache.


STEP 1: Code::Blocks (MinGW shoho) install korun
--------------------------------------------------------------
1. Browser e jan:   https://www.codeblocks.org/downloads/binaries/
2. Windows section theke ei file ta download korun:
        codeblocks-20.03mingw-setup.exe
   (nam er moddhe "mingw" thakte hobe; "mingw" chhara file e compiler thake na)
3. Install korun (Next, Next ... Full installation, default path e).
   Default path:   C:\Program Files\CodeBlocks
   (kono kono PC te: C:\Program Files (x86)\CodeBlocks)
4. Ei installer er MinGW compiler 32-bit (GCC 8.1.0). graphics.h library
   (libbgi.a) 32-bit er jonno banano, tai EI compiler ta-i lagbe.
   Alada 64-bit MinGW (winlibs, MSYS2 etc.) use korben na.


STEP 2: graphics.h ar libbgi.a download korun
--------------------------------------------------------------
Duita file lagbe:   graphics.h    ar    libbgi.a
(WinBGIm library, Michael Main er version)

Source:
   https://home.cs.colorado.edu/~main/bgi/
   (ei site e WinBGIm library er documentation ar download ache)

Download na pele GitHub theke:
   https://github.com/SagarGaniga/Graphics-Library
   (ekhane graphics.h ar libbgi.a deya ache)

Download kora file duita Desktop ba Downloads folder e rakhun.


STEP 3: Duita file copy korun
--------------------------------------------------------------
Dhori Code::Blocks install hoyeche  C:\Program Files\CodeBlocks  e.

   graphics.h   ->   C:\Program Files\CodeBlocks\MinGW\include
   libbgi.a     ->   C:\Program Files\CodeBlocks\MinGW\lib

(Copy korar somoy "Administrator permission" chaile Continue dien.)
Ekhane sudhu 2 ta file copy hobe, kono file replace korte hobe na.


STEP 4: Code::Blocks e linker option set korun (ekbar-i korle hobe)
--------------------------------------------------------------
1. Code::Blocks open korun.
2. Menu:  Settings  ->  Compiler...
3. Upore "Selected compiler" e   GNU GCC Compiler   thakte hobe.
4. "Linker settings" tab e jan.
5. Nicher boro box "Other linker options:" e ei line ta paste korun:

      -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

6. OK click korun.

(Eta "global" setting, tai pore je kono project/file e kaj korbe.)


STEP 5: Code run korun
--------------------------------------------------------------
Sohoj upay (project chhara):
1. Code::Blocks e:  File -> Open  -> ekta .cpp file select korun
   (jemon Exp09_Cohen_Sutherland_Line_Clipping.cpp).
2. Build and Run:   F9   (ba Build menu -> Build and run).
3. Ekta console window ashbe. Oikhane input din (jemon window ar line
   er coordinate), tarpor Enter chapun.
4. Graphics window khulbe. Oi window er upor click kore jekono key
   chapun (getch() ei key er jonno wait kore), tahole window bondho hobe.
5. Graphics window kokhono console er pichone chole gele taskbar theke
   khuje nin.

Project diye korte chaile:
   File -> New -> Project -> Console application -> C++ ->
   project er nam din -> Finish -> main.cpp er sob code delete kore
   amader code paste korun -> F9.


Console e ki input dite hobe (sample input)
--------------------------------------------------------------
Je input diye PDF e output dekhano hoyeche (space diye alada, Enter diye
porer line):

Exp01   Enter end points (x1 y1 x2 y2):          50 50 450 300
Exp02   Enter end points (x1 y1 x2 y2):          50 50 450 300
Exp03   Enter radius:  60      Enter centre:     100 300
Exp04   Enter radius:  100     Enter centre:     300 250
Exp05   Enter radius:  100     Enter centre:     300 250
Exp06   vertices: 3   (100 100) (200 100) (150 180)
        translation: 80 60     angle: 30     scaling: 1.5 1.5
Exp07   vertices: 3   (100 100) (200 100) (150 180)
        new origin: 60 40      axes angle: 20    axes scale: 2 2
Exp08   vertices: 4   (100 100) (200 100) (200 160) (100 160)
        shear factors: 0.5 0.4
Exp09   window: 150 100 350 300      line: 50 50 450 250
Exp10   window: 150 100 350 300      line: 50 50 450 250
Exp11   window: 150 100 350 300      vertices: 8
        (100 50) (400 50) (400 350) (320 350) (320 80) (180 80) (180 350) (100 350)
Exp12   window: 150 100 350 300      vertices: 5
        (100 150) (250 40) (420 160) (300 340) (130 270)
Exp13   control points: 4   (50 50) (120 330) (300 330) (380 60)
Exp14   choice: 2     semi-axes: 60 40 60     rotation: 30     tilt: 30
Exp15   control points: 7   (40 80) (90 300) (170 340) (250 150) (330 120) (400 280) (470 300)
Exp16   triangles: 3
        T1: 20 20 50 200 40 50 100 200 50     colour 12
        T2: 40 150 10 230 100 90 120 240 60   colour 2
        T3: 140 20 30 240 60 30 200 160 30    colour 9
Exp17   (Exp16 er moto same 3 ta triangle)    scan line number: 100
Exp18   (Exp16 er moto same 3 ta triangle)

Exp16, 17, 18 er output image ek-i ashe.


Somossha hole ki korben (Troubleshooting)
--------------------------------------------------------------
1) error: graphics.h: No such file or directory
   -> graphics.h ta  ...\CodeBlocks\MinGW\include  e copy hoyni.
      STEP 3 abar dekhun.

2) cannot find -lbgi
   -> libbgi.a ta  ...\CodeBlocks\MinGW\lib  e copy hoyni.

3) skipping incompatible libbgi.a  /  file in wrong format
   -> Compiler 64-bit. STEP 1 er 32-bit MinGW wala Code::Blocks
      (codeblocks-20.03mingw-setup.exe) use korun.

4) undefined reference to `initwindow'  ba `line'  ba `getch'
   -> STEP 4 er linker option gulo set hoyni. Settings -> Compiler ->
      Linker settings -> Other linker options e line ta abar paste korun.
      (-lbgi  sobar age thakte hobe.)

5) "warning: ... deprecated ... string constant" type warning
   -> eta warning, error na. Ignore korte paren.

6) Console e input niye graphics window ashe na
   -> Taskbar e dekhun, window pichone lukiye thakte pare.


Note:
Ei code gulo Windows (WinBGIm) ar Linux (SDL_bgi) duita-tei chole.
Windows e initwindow(width, height) ei form e lekha ache, tai kono
poriborton lagbe na.
