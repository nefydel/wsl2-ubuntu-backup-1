# include <SFML/Graphics.hpp>
# include <iostream>
# include <thread>
# include <chrono>
# include <random>
# include <cmath>

int main () {
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600; 
    const std::string TITLE = "Pong";
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), TITLE);

    // Initialize Ball
    const sf::Vector2f BALL_SIZE = sf::Vector2f(25.0f, 25.0f);
    constexpr float BALL_SPEED = 500.0f;
    sf::RectangleShape ball(BALL_SIZE);
    ball.setPosition(WINDOW_WIDTH / 2.0f - BALL_SIZE.x / 2.0f, WINDOW_HEIGHT / 2.0f - BALL_SIZE.y / 2.0f);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> randomBallDirectionX(0, 1);
    std::uniform_real_distribution<> randomBallDirectionY(0, 0.5);

    signed char ballDirectionX = randomBallDirectionX(gen) * 2 - 1;
    float ballDirectionY = std::pow(randomBallDirectionY(gen) * 2 - 0.5, 2.0);

    ball.setFillColor(ballDirectionX > 0 ? sf::Color::Yellow: sf::Color::Cyan);

    // Initialize Paddles
    const sf::Vector2f PADDLE_SIZE = sf::Vector2f(25.0f, 100.0f);
    constexpr float PADDLE_SPEED = 1000.0f;

    sf::RectangleShape leftPaddle(PADDLE_SIZE);
    leftPaddle.setFillColor(sf::Color::Yellow);
    leftPaddle.setPosition(0, WINDOW_HEIGHT / 2 - PADDLE_SIZE.y / 2);
    signed char leftPaddleDirectionY = 0;

    sf::RectangleShape rightPaddle(PADDLE_SIZE);
    rightPaddle.setFillColor(sf::Color::Cyan);
    rightPaddle.setPosition(WINDOW_WIDTH - PADDLE_SIZE.x, WINDOW_HEIGHT / 2 - PADDLE_SIZE.y / 2);
    signed char rightPaddleDirectionY = 0;

    // Delta Time
    sf::Clock clock;

    // Initialize Fonts
    sf::Font monospace;
    if (!monospace.loadFromFile("monospace.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return -1;
    }

    // Initialize Win Text
    sf::Text winText;
    winText.setFont(monospace);
    winText.setCharacterSize(50);
    winText.setPosition(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 4);

    // State Control
    bool isRunning = true;

    // Main Window Loop
    while (window.isOpen()) {
        if (!isRunning) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            window.close();
        }

        float deltaTime = clock.restart().asSeconds();
        sf::Event event;
        while (window.pollEvent(event)) if (event.type == sf::Event::Closed) window.close();
        window.clear(sf::Color::Black);

        window.draw(leftPaddle);
        window.draw(rightPaddle);
        window.draw(ball);

        // Paddle Control and Movement
        if (leftPaddle.getPosition().y <= 0) {
            leftPaddleDirectionY = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) leftPaddleDirectionY = 1;
        } else if (leftPaddle.getPosition().y + PADDLE_SIZE.y >= WINDOW_HEIGHT) {
            leftPaddleDirectionY = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) leftPaddleDirectionY = -1;
        } else {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) leftPaddleDirectionY = 1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) leftPaddleDirectionY = -1;
        }

        if (rightPaddle.getPosition().y <= 0) {
            rightPaddleDirectionY = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) rightPaddleDirectionY = 1;
        } else if (rightPaddle.getPosition().y + PADDLE_SIZE.y >= WINDOW_HEIGHT) {
            rightPaddleDirectionY = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) rightPaddleDirectionY = -1;
        } else {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) rightPaddleDirectionY = 1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) rightPaddleDirectionY = -1;
        }

        leftPaddle.move(0, PADDLE_SPEED * leftPaddleDirectionY * deltaTime);
        rightPaddle.move(0, PADDLE_SPEED * rightPaddleDirectionY * deltaTime);

        // Ball Physics
        if (ball.getPosition().x + BALL_SIZE.x >= WINDOW_WIDTH - PADDLE_SIZE.x
            && ball.getPosition().y >= rightPaddle.getPosition().y
            && ball.getPosition().y - BALL_SIZE.y <= rightPaddle.getPosition().y + PADDLE_SIZE.y) {
            ballDirectionX = -1;
            ball.setFillColor(sf::Color::Cyan);
        } else if (ball.getPosition().x <= PADDLE_SIZE.x
            && ball.getPosition().y >= leftPaddle.getPosition().y
            && ball.getPosition().y - BALL_SIZE.y <= leftPaddle.getPosition().y + PADDLE_SIZE.y) {
            ballDirectionX = 1;
            ball.setFillColor(sf::Color::Yellow);
        }

        if (ball.getPosition().x + BALL_SIZE.x >= WINDOW_WIDTH
            || ball.getPosition().x <= 0) {
            ballDirectionX = 0;

            if (ball.getPosition().x <= 0) {
                winText.setFillColor(sf::Color::Cyan);
                winText.setString("Cyan wins!");
            } else {
                winText.setFillColor(sf::Color::Yellow);
                winText.setString("Yellow wins!");
            }
            window.draw(winText);
            isRunning = false;            
        }

        if (ball.getPosition().y <= 0 || ball.getPosition().y + BALL_SIZE.y >= WINDOW_HEIGHT) ballDirectionY *= -1;
        ball.move(BALL_SPEED * ballDirectionX * deltaTime, BALL_SPEED * ballDirectionY * deltaTime);
        window.display();
    }

    return 0;
}