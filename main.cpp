#include<SFML/Graphics.hpp>
#include<cstdlib>
#include<ctime>
#include<sstream>
#include<vector>
#include"Car.h"
using namespace sf;
using namespace std;

int main()
{
    VideoMode vm(960, 540);
    RenderWindow window(vm, "Car Dodging Game");
    window.setFramerateLimit(60);

    srand(static_cast<unsigned int>(time(0)));

    Texture playerTexture;
    Texture enemyTexture1;
    Texture enemyTexture2;
    Texture enemyTexture3;
    playerTexture.loadFromFile("C:\Users\HP\OneDrive\Desktop\Projects\Ankush_GPWC\Assets\WhiteCar.png");
    enemyTexture1.loadFromFile("C:\Users\HP\OneDrive\Desktop\Projects\Ankush_GPWC\Assets\RedCar1.png");
    enemyTexture2.loadFromFile("C:\Users\HP\OneDrive\Desktop\Projects\Ankush_GPWC\Assets\YellowCar1.png");
    enemyTexture3.loadFromFile("C:\Users\HP\OneDrive\Desktop\Projects\Ankush_GPWC\Assets\RedCar2.png");

    Font font;
    font.loadFromFile("C:\Windows\Fonts\arial.ttf");

    Text hud;
    hud.setFont(font);
    hud.setCharacterSize(24);
    hud.setFillColor(Color::White);
    hud.setPosition(20, 15);

    Text message;
    message.setFont(font);
    message.setCharacterSize(28);
    message.setFillColor(Color::White);
    message.setPosition(190, 190);

    RectangleShape road(Vector2f(560, 540));
    road.setFillColor(Color(45, 45, 45));
    road.setPosition(200, 0);

    RectangleShape grassLeft(Vector2f(200, 540));
    grassLeft.setFillColor(Color(28, 95, 45));
    grassLeft.setPosition(0, 0);

    RectangleShape grassRight(Vector2f(200, 540));
    grassRight.setFillColor(Color(28, 95, 45));
    grassRight.setPosition(760, 0);

    RectangleShape laneMark(Vector2f(8, 70));
    laneMark.setFillColor(Color::White);

    float lanes[4] = {240, 370, 500, 630};
    PlayerCar player(playerTexture, lanes[1], 410);
    vector<EnemyCar> enemies;
    Clock clock;
    Clock spawnClock;

    int score = 0;
    int difficulty = 1;
    float baseSpeed = 180.0f;
    float spawnTime = 1.25f;
    bool playing = false;
    bool gameOver = false;
    bool paused = false;

    while (window.isOpen())
    {
        Event event1;
        while (window.pollEvent(event1))
        {
            if (event1.type == Event::Closed)
            {
                window.close();
            }

            if (event1.type == Event::KeyPressed)
            {
                if (event1.key.code == Keyboard::Num1)
                {
                    difficulty = 1;
                    baseSpeed = 180.0f;
                    spawnTime = 1.30f;
                }
                if (event1.key.code == Keyboard::Num2)
                {
                    difficulty = 2;
                    baseSpeed = 230.0f;
                    spawnTime = 1.00f;
                }
                if (event1.key.code == Keyboard::Num3)
                {
                    difficulty = 3;
                    baseSpeed = 290.0f;
                    spawnTime = 0.75f;
                }
                if (event1.key.code == Keyboard::Enter)
                {
                    playing = true;
                    gameOver = false;
                    paused = false;
                    score = 0;
                    enemies.clear();
                    player.reset(lanes[1], 410);
                    clock.restart();
                    spawnClock.restart();
                }
                if (event1.key.code == Keyboard::P && playing && !gameOver)
                {
                    paused = !paused;
                }
                if (event1.key.code == Keyboard::Escape)
                {
                    window.close();
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
        {
            player.moveLeft();
        }
        else
        {
            player.stopLeft();
        }

        if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
        {
            player.moveRight();
        }
        else
        {
            player.stopRight();
        }

        Time dt = clock.restart();

        if (playing && !gameOver && !paused)
        {
            float speedLevel = baseSpeed + score * 6.0f;

            if (spawnClock.getElapsedTime().asSeconds() > spawnTime)
            {
                Texture* texture = &enemyTexture1;
                int carChoice = rand() % 3;
                if (carChoice == 1)
                {
                    texture = &enemyTexture2;
                }
                if (carChoice == 2)
                {
                    texture = &enemyTexture3;
                }

                float randomSpeed = speedLevel + static_cast<float>(rand() % 80);
                int lane = rand() % 4;
                enemies.push_back(EnemyCar(*texture, lanes[lane], -120, randomSpeed));
                spawnClock.restart();
            }

            player.update(dt);

            for (int i = 0; i < static_cast<int>(enemies.size()); i++)
            {
                enemies[i].update(dt);

                if (!enemies[i].hasPassed() && enemies[i].getPosition().top > player.getPosition().top)
                {
                    score++;
                    enemies[i].markPassed();
                }

                if (enemies[i].getPosition().intersects(player.getPosition()))
                {
                    gameOver = true;
                    playing = false;
                }
            }

            for (int i = static_cast<int>(enemies.size()) - 1; i >= 0; i--)
            {
                if (enemies[i].isOffScreen(540))
                {
                    enemies.erase(enemies.begin() + i);
                }
            }
        }

        stringstream ss;
        ss << "Score: " << score << "    Difficulty: " << difficulty
           << "    Speed: " << static_cast<int>(baseSpeed + score * 6.0f)
           << "    P: Pause";
        hud.setString(ss.str());

        window.clear();
        window.draw(grassLeft);
        window.draw(grassRight);
        window.draw(road);

        for (int y = -20; y < 540; y += 110)
        {
            laneMark.setPosition(340, static_cast<float>(y));
            window.draw(laneMark);
            laneMark.setPosition(480, static_cast<float>(y));
            window.draw(laneMark);
            laneMark.setPosition(620, static_cast<float>(y));
            window.draw(laneMark);
        }

        for (int i = 0; i < static_cast<int>(enemies.size()); i++)
        {
            window.draw(enemies[i].getSprite());
        }

        window.draw(player.getSprite());
        window.draw(hud);

        if (!playing && !gameOver)
        {
            message.setString("CAR DODGING GAME\n\n1 Easy   2 Medium   3 Hard\nEnter: Start\nLeft/Right or A/D: Move");
            window.draw(message);
        }

        if (paused)
        {
            message.setString("PAUSED\n\nPress P to Resume");
            window.draw(message);
        }

        if (gameOver)
        {
            stringstream gameOverText;
            gameOverText << "GAME OVER\n\nScore: " << score << "\nPress Enter to Restart";
            message.setString(gameOverText.str());
            window.draw(message);
        }

        window.display();
    }

    return 0;
}
