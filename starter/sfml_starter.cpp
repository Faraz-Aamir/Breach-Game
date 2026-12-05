// =====================================================================
//  Programming Fundamentals - SFML STARTER CODE
//  Works with SFML 2.5 and 2.6 on Ubuntu.
//
//  Compile and run:
//      g++ sfml_starter.cpp -o starter -lsfml-graphics -lsfml-window -lsfml-system
//      ./starter
//
//  What this program shows:
//      1. The rules your project must follow:
//           - main() makes ONE function call
//           - no global variables (only const values)
//           - every task is done in its own function
//           - data is passed to functions as parameters (arrays / pointers)
//      2. Opening a window and running the game loop
//      3. Drawing rectangles, circles, triangles, lines and text
//      4. Drawing a tile map stored in a 2D char array
//      5. Keyboard input (events and held keys), mouse clicks, typed characters
//      6. Moving something smoothly using sf::Clock
//
//  CONTROLS:  Arrow keys = move the blue square (one tile per press)
//             Left click = change a floor tile to a wall and back
//             Type any key = shows the character you typed
//             Esc        = close the window
// =====================================================================

#include <iostream>
#include <SFML/Graphics.hpp>

// --------------------- Constants (allowed as globals) ----------------
const int ROWS     = 10;               // map rows
const int COLS     = 15;               // map columns
const int TILE     = 40;               // tile size in pixels
const int PANEL_W  = 200;              // side panel width
const int WIN_W    = COLS * TILE + PANEL_W;   // 800
const int WIN_H    = ROWS * TILE;             // 400
const int TEXT_MAX = 40;               // max length of a message

const char START_MAP[ROWS][COLS + 1] = {
    "###############",
    "#.............#",
    "#..####.......#",
    "#..#..........#",
    "#..#....X.....#",
    "#.......####..#",
    "#.............#",
    "#..X..........#",
    "#.............#",
    "###############"
};

// ----------------------------- Prototypes ----------------------------
void runProgram();

// Drawing helpers
void drawRectangle(sf::RenderWindow* window, float x, float y, float w, float h, sf::Color color);
void drawCircle(sf::RenderWindow* window, float centerX, float centerY, float radius, sf::Color color);
void drawTriangle(sf::RenderWindow* window, float x1, float y1, float x2, float y2,
                  float x3, float y3, sf::Color color);
void drawLine(sf::RenderWindow* window, float x1, float y1, float x2, float y2, sf::Color color);
void drawTextAt(sf::RenderWindow* window, sf::Font* font, const char* text,
                float x, float y, int size, sf::Color color);

// Program logic
bool loadFont(sf::Font* font);
void copyMap(char dest[][COLS + 1], const char src[][COLS + 1]);
void handleEvents(sf::RenderWindow* window, char map[][COLS + 1], int* playerRow,
                  int* playerCol, char* typedChar);
void movePlayer(char map[][COLS + 1], int* playerRow, int* playerCol, int dRow, int dCol);
void toggleTile(char map[][COLS + 1], int mouseX, int mouseY);
void updateMover(float* moverX, int* moverDir, float speed, float seconds);
void intToText(int value, char* out);
void makeLabel(char* out, const char* label, int value);

// Screen drawing
void drawMap(sf::RenderWindow* window, char map[][COLS + 1]);
void drawPanel(sf::RenderWindow* window, sf::Font* font, int playerRow, int playerCol,
               float seconds, char typedChar);
void drawScene(sf::RenderWindow* window, sf::Font* font, char map[][COLS + 1],
               int playerRow, int playerCol, float moverX, float seconds, char typedChar);

// =====================================================================
//                                 main
// =====================================================================
int main()
{
    runProgram();
    return 0;
}

// =====================================================================
//  runProgram: creates the window and all data, then runs the game loop.
//  Every variable lives here (or in other functions), never as a global.
// =====================================================================
void runProgram()
{
    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "PF - SFML Starter");
    window.setFramerateLimit(60);                 // at most 60 frames per second

    sf::Font font;
    bool hasFont = loadFont(&font);
    if (!hasFont)
        std::cout << "Warning: no font found, text will not be drawn.\n";

    char map[ROWS][COLS + 1];
    copyMap(map, START_MAP);

    int   playerRow = 1, playerCol = 1;           // player position in tiles
    float moverX    = TILE * 1.5f;                // red circle position in pixels
    int   moverDir  = 1;                          // +1 right, -1 left
    char  typedChar = ' ';                        // last character typed

    sf::Clock frameClock;                         // time since the last frame
    sf::Clock totalClock;                         // time since the program started

    // ------------------------ The game loop ------------------------
    while (window.isOpen())
    {
        // 1. Input
        handleEvents(&window, map, &playerRow, &playerCol, &typedChar);

        // 2. Update (seconds since last frame -> smooth movement)
        float frameSeconds = frameClock.restart().asSeconds();
        updateMover(&moverX, &moverDir, 120.0f, frameSeconds);

        // 3. Draw
        window.clear(sf::Color(18, 20, 28));
        drawScene(&window, hasFont ? &font : nullptr, map, playerRow, playerCol,
                  moverX, totalClock.getElapsedTime().asSeconds(), typedChar);
        window.display();
    }
}

// =====================================================================
//                            Input handling
// =====================================================================

// Reads every waiting event (window close, key press, mouse click, typing).
void handleEvents(sf::RenderWindow* window, char map[][COLS + 1], int* playerRow,
                  int* playerCol, char* typedChar)
{
    sf::Event event;
    while (window->pollEvent(event))
    {
        switch (event.type)
        {
            case sf::Event::Closed:
                window->close();
                break;

            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Escape) window->close();
                if (event.key.code == sf::Keyboard::Up)     movePlayer(map, playerRow, playerCol, -1,  0);
                if (event.key.code == sf::Keyboard::Down)   movePlayer(map, playerRow, playerCol,  1,  0);
                if (event.key.code == sf::Keyboard::Left)   movePlayer(map, playerRow, playerCol,  0, -1);
                if (event.key.code == sf::Keyboard::Right)  movePlayer(map, playerRow, playerCol,  0,  1);
                break;

            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left)
                    toggleTile(map, event.mouseButton.x, event.mouseButton.y);
                break;

            case sf::Event::TextEntered:
                // unicode holds the typed character. Keep only normal ASCII (32-126).
                if (event.text.unicode >= 32 && event.text.unicode <= 126)
                    *typedChar = (char)event.text.unicode;
                break;

            default:
                break;
        }
    }
    // NOTE: to check if a key is being HELD DOWN (not just pressed once), use
    //       sf::Keyboard::isKeyPressed(sf::Keyboard::Left) inside your update code.
}

// Moves the player one tile unless the target tile is a wall.
void movePlayer(char map[][COLS + 1], int* playerRow, int* playerCol, int dRow, int dCol)
{
    int newRow = *playerRow + dRow;
    int newCol = *playerCol + dCol;

    if (newRow < 0 || newRow >= ROWS || newCol < 0 || newCol >= COLS)
        return;
    if (map[newRow][newCol] == '#')
        return;

    *playerRow = newRow;
    *playerCol = newCol;
}

// Converts a mouse position to a tile and switches floor <-> wall (inner tiles only).
void toggleTile(char map[][COLS + 1], int mouseX, int mouseY)
{
    int col = mouseX / TILE;
    int row = mouseY / TILE;

    if (row <= 0 || row >= ROWS - 1 || col <= 0 || col >= COLS - 1)
        return;                                   // border or side panel

    if (map[row][col] == '.')      map[row][col] = '#';
    else if (map[row][col] == '#') map[row][col] = '.';
}

// Moves a value back and forth. speed is in pixels per second.
void updateMover(float* moverX, int* moverDir, float speed, float seconds)
{
    float minX = TILE * 1.5f;
    float maxX = (COLS - 1.5f) * TILE;

    *moverX += (*moverDir) * speed * seconds;
    if (*moverX > maxX) { *moverX = maxX; *moverDir = -1; }
    if (*moverX < minX) { *moverX = minX; *moverDir =  1; }
}

// =====================================================================
//                           Small helpers
// =====================================================================

// Tries the Ubuntu system font first, then a font.ttf next to the program.
bool loadFont(sf::Font* font)
{
    if (font->loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        return true;
    return font->loadFromFile("font.ttf");
}

// Copies the starting map into the editable map, character by character.
void copyMap(char dest[][COLS + 1], const char src[][COLS + 1])
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c <= COLS; c++)           // <= so the '\0' is copied too
            dest[r][c] = src[r][c];
}

// Converts an int to text without any library: 345 -> "345".
void intToText(int value, char* out)
{
    char digits[12];
    int  count = 0;
    int  pos   = 0;

    if (value == 0) { out[0] = '0'; out[1] = '\0'; return; }
    if (value < 0)  { out[pos++] = '-'; value = -value; }

    while (value > 0)
    {
        digits[count++] = (char)('0' + value % 10);
        value /= 10;
    }
    while (count > 0)
        out[pos++] = digits[--count];
    out[pos] = '\0';
}

// Builds "label" + number into out, e.g. makeLabel(out, "Row: ", 3) -> "Row: 3".
void makeLabel(char* out, const char* label, int value)
{
    char* p = out;
    while (*label != '\0')                        // copy the label with pointers
        *p++ = *label++;
    intToText(value, p);                          // write the number after it
}

// =====================================================================
//                           Drawing helpers
// =====================================================================
void drawRectangle(sf::RenderWindow* window, float x, float y, float w, float h, sf::Color color)
{
    sf::RectangleShape rect(sf::Vector2f(w, h));
    rect.setPosition(x, y);
    rect.setFillColor(color);
    window->draw(rect);
}

void drawCircle(sf::RenderWindow* window, float centerX, float centerY, float radius, sf::Color color)
{
    sf::CircleShape circle(radius);
    circle.setOrigin(radius, radius);             // position = centre, not top-left
    circle.setPosition(centerX, centerY);
    circle.setFillColor(color);
    window->draw(circle);
}

void drawTriangle(sf::RenderWindow* window, float x1, float y1, float x2, float y2,
                  float x3, float y3, sf::Color color)
{
    sf::ConvexShape triangle(3);
    triangle.setPoint(0, sf::Vector2f(x1, y1));
    triangle.setPoint(1, sf::Vector2f(x2, y2));
    triangle.setPoint(2, sf::Vector2f(x3, y3));
    triangle.setFillColor(color);
    window->draw(triangle);
}

void drawLine(sf::RenderWindow* window, float x1, float y1, float x2, float y2, sf::Color color)
{
    sf::Vertex line[2] = { sf::Vertex(sf::Vector2f(x1, y1), color),
                           sf::Vertex(sf::Vector2f(x2, y2), color) };
    window->draw(line, 2, sf::Lines);
}

// Draws a char array as text. If font is nullptr (not loaded), nothing is drawn.
void drawTextAt(sf::RenderWindow* window, sf::Font* font, const char* text,
                float x, float y, int size, sf::Color color)
{
    if (font == nullptr)
        return;
    sf::Text label(text, *font, size);            // a char array works directly
    label.setPosition(x, y);
    label.setFillColor(color);
    window->draw(label);
}

// =====================================================================
//                            Screen drawing
// =====================================================================

// Draws every tile of the map using a switch on its character.
void drawMap(sf::RenderWindow* window, char map[][COLS + 1])
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            float x = (float)(c * TILE);
            float y = (float)(r * TILE);

            switch (map[r][c])
            {
                case '#':
                    drawRectangle(window, x, y, TILE, TILE, sf::Color(80, 86, 104));
                    break;
                case 'X':
                    drawRectangle(window, x, y, TILE, TILE, sf::Color(32, 36, 46));
                    drawTriangle(window, x + TILE / 2.0f, y + 8, x + TILE - 8, y + TILE - 8,
                                 x + 8, y + TILE - 8, sf::Color(250, 205, 50));
                    break;
                default:
                    drawRectangle(window, x, y, TILE, TILE, sf::Color(32, 36, 46));
                    break;
            }
            // thin grid lines on the right and bottom edge of each tile
            drawLine(window, x + TILE, y, x + TILE, y + TILE, sf::Color(45, 50, 62));
            drawLine(window, x, y + TILE, x + TILE, y + TILE, sf::Color(45, 50, 62));
        }
    }
}

// Draws the information panel on the right side.
void drawPanel(sf::RenderWindow* window, sf::Font* font, int playerRow, int playerCol,
               float seconds, char typedChar)
{
    float px = (float)(COLS * TILE);
    char  line[TEXT_MAX];

    drawRectangle(window, px, 0, PANEL_W, WIN_H, sf::Color(26, 28, 38));
    drawTextAt(window, font, "SFML STARTER", px + 16, 16, 20, sf::Color(240, 80, 80));

    makeLabel(line, "Row: ", playerRow);
    drawTextAt(window, font, line, px + 16, 60, 16, sf::Color::White);
    makeLabel(line, "Col: ", playerCol);
    drawTextAt(window, font, line, px + 16, 84, 16, sf::Color::White);
    makeLabel(line, "Seconds: ", (int)seconds);
    drawTextAt(window, font, line, px + 16, 108, 16, sf::Color::White);

    char typed[] = "Typed:  ?";
    typed[8] = typedChar;                         // replace '?' with the typed char
    drawTextAt(window, font, typed, px + 16, 132, 16, sf::Color(250, 205, 50));

    // A bar that fills up every 5 seconds (e.g. a health or alarm meter)
    float fill = (seconds - 5 * (int)(seconds / 5)) / 5.0f;
    drawRectangle(window, px + 16, 170, PANEL_W - 32, 14, sf::Color(50, 54, 68));
    drawRectangle(window, px + 16, 170, (PANEL_W - 32) * fill, 14, sf::Color(80, 200, 120));

    drawTextAt(window, font, "Arrows: move",    px + 16, WIN_H - 80, 13, sf::Color(150, 156, 175));
    drawTextAt(window, font, "Click: wall",     px + 16, WIN_H - 60, 13, sf::Color(150, 156, 175));
    drawTextAt(window, font, "Esc: quit",       px + 16, WIN_H - 40, 13, sf::Color(150, 156, 175));
}

// Draws one complete frame: map, moving circle, player, panel.
void drawScene(sf::RenderWindow* window, sf::Font* font, char map[][COLS + 1],
               int playerRow, int playerCol, float moverX, float seconds, char typedChar)
{
    drawMap(window, map);

    // moving red circle along row 6
    drawCircle(window, moverX, 6 * TILE + TILE / 2.0f, TILE / 3.0f, sf::Color(230, 70, 70));

    // the player: a blue square with a small margin inside its tile
    drawRectangle(window, playerCol * TILE + 6.0f, playerRow * TILE + 6.0f,
                  TILE - 12, TILE - 12, sf::Color(60, 140, 250));

    drawPanel(window, font, playerRow, playerCol, seconds, typedChar);
}
