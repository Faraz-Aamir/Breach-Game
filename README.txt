BREACH - Programming Fundamentals Project

MENU
Click a menu option, or use Up/Down and Enter.

CONTROLS
Arrow keys: move (hold to repeat)
E: use an unsolved terminal
P: pause or resume
Left/Right: change the Caesar decoder trial shift
F5: switch puzzle type
F1: run the required PIN brute-force helper
Esc: close the puzzle or return from a menu screen

BUILD ON UBUNTU
g++ main.cpp -o breach -lsfml-graphics -lsfml-window -lsfml-system
Run ./breach from this project folder so relative data paths work.

BUILD ON WINDOWS (LOCAL DEVELOPMENT)
Open a Visual Studio Developer Command Prompt in this folder, then run:
cl /EHsc /MD /std:c++14 /I"C:\SFML-2.6.2\include" main.cpp /link /LIBPATH:"C:\SFML-2.6.2\lib" sfml-graphics.lib sfml-window.lib sfml-system.lib
Run main.exe from this project folder. The SFML runtime DLLs must be beside the executable.

BONUS COMPONENTS
Optional save/load and sound bonuses were not attempted. The PIN brute-force helper is part of the required puzzle specification.

KNOWN ISSUES
The Windows build was compiled and launched. The required Ubuntu build still needs to be run on Ubuntu with SFML 2.5 or 2.6 before submission.
