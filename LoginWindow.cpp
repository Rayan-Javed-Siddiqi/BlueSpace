#include "LoginWindow.h"
#include "SocialNetworkApp.h"
#include "UIHelpers.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include <fstream>

std::vector<std::string> LoginWindow::users = {};

LoginWindow::LoginWindow()
    : ownsWindow(true), isSignup(false), isLoginSuccessful(false) {
    window = new sf::RenderWindow(sf::VideoMode(500, 300), "Login/Signup Window");
    initializeUI();
}

LoginWindow::LoginWindow(sf::RenderWindow& existingWindow)
    : window(&existingWindow), ownsWindow(false), isSignup(false), isLoginSuccessful(false) {
    initializeUI();
}

void LoginWindow::initializeUI() {
    loadUsers();

    if (!font.loadFromFile("Roboto-Black.ttf")) {
        std::cout << "Error loading font!" << std::endl;
    }

    // Get window dimensions
    float winWidth = 800.0f;
    float winHeight = 600.0f;
    if (window) {
        winWidth = static_cast<float>(window->getSize().x);
        winHeight = static_cast<float>(window->getSize().y);
    }

    sf::Color navyBlue(10, 25, 47);
    sf::Color skyBlue(100, 200, 255);
    sf::Color lightBlue(220, 235, 255);

    // Initialize title (large and bold)
    title.setFont(font);
    title.setString("Social Network");
    title.setCharacterSize(28);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition((winWidth - title.getLocalBounds().width) / 2.f, 130.f);

    // Initialize user input label (small and modern)
    userLabel.setFont(font);
    userLabel.setString("Enter User ID:");
    userLabel.setCharacterSize(14);
    userLabel.setFillColor(lightBlue);
    
    // Initialize input box (spacious and dark)
    float boxWidth = 320.f;
    float boxHeight = 46.f;
    userInputBox.setSize(sf::Vector2f(boxWidth, boxHeight));
    userInputBox.setPosition((winWidth - boxWidth) / 2.f, 225.f);
    userInputBox.setFillColor(sf::Color(5, 45, 95));

    // Align label left-aligned right above input box
    userLabel.setPosition(userInputBox.getPosition().x, userInputBox.getPosition().y - 25.f);

    // Initialize input text (indented for user silhouette icon)
    userInputText.setFont(font);
    userInputText.setCharacterSize(16);
    userInputText.setFillColor(sf::Color::White);
    userInputText.setPosition(userInputBox.getPosition().x + 40.f, userInputBox.getPosition().y + 11.f);

    // Initialize buttons
    float btnWidth = 320.f;
    float btnHeight = 46.f;
    
    buttonLogin.setSize(sf::Vector2f(btnWidth, btnHeight));
    buttonLogin.setPosition(userInputBox.getPosition().x, 300.f);
    buttonLogin.setFillColor(skyBlue);
    
    buttonSignup.setSize(sf::Vector2f(btnWidth, btnHeight));
    buttonSignup.setPosition(userInputBox.getPosition().x, 365.f);
    buttonSignup.setFillColor(sf::Color(0, 110, 245));

    // Initialize button text
    buttonLoginText.setFont(font);
    buttonLoginText.setString("LOGIN");
    buttonLoginText.setCharacterSize(15);
    buttonLoginText.setFillColor(navyBlue);
    buttonLoginText.setStyle(sf::Text::Bold);
    buttonLoginText.setPosition(
        buttonLogin.getPosition().x + (btnWidth - buttonLoginText.getLocalBounds().width) / 2.f - buttonLoginText.getLocalBounds().left,
        buttonLogin.getPosition().y + (btnHeight - buttonLoginText.getLocalBounds().height) / 2.f - buttonLoginText.getLocalBounds().top
    );

    buttonSignupText.setFont(font);
    buttonSignupText.setString("SIGN UP");
    buttonSignupText.setCharacterSize(15);
    buttonSignupText.setFillColor(sf::Color::White);
    buttonSignupText.setStyle(sf::Text::Bold);
    buttonSignupText.setPosition(
        buttonSignup.getPosition().x + (btnWidth - buttonSignupText.getLocalBounds().width) / 2.f - buttonSignupText.getLocalBounds().left,
        buttonSignup.getPosition().y + (btnHeight - buttonSignupText.getLocalBounds().height) / 2.f - buttonSignupText.getLocalBounds().top
    );

    // Initialize error message
    errorMessage.setFont(font);
    errorMessage.setCharacterSize(14);
    errorMessage.setFillColor(sf::Color(255, 120, 120));
    errorMessage.setString("");
    errorMessage.setPosition((winWidth - errorMessage.getLocalBounds().width) / 2.f, 440.f);
}

LoginWindow::~LoginWindow() {
    if (ownsWindow && window != nullptr) {
        window->close();
        delete window;
    }
}

void LoginWindow::loadUsers() {
    std::ifstream file(USERS_FILE);
    std::string line;
    users.clear();
    while (std::getline(file, line)) {
        if (!line.empty()) {
            users.push_back(line);
        }
    }
}

void LoginWindow::saveUsers() {
    std::ofstream file(USERS_FILE);
    for (const auto& user : users) {
        file << user << std::endl;
    }
}

bool LoginWindow::isValidUserId(const std::string& id) const {
    if (id.empty() || id.length() > MAX_INPUT_LENGTH) return false;
    return std::all_of(id.begin(), id.end(), [](char c) {
        return std::isalnum(c) || c == '_';
    });
}

void LoginWindow::updateButtonColors() {
    sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
    sf::Color navyBlue(10, 25, 47);
    sf::Color skyBlue(100, 200, 255);
    
    // Login button hover: skyBlue turns to solid white
    if (buttonLogin.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        buttonLogin.setFillColor(sf::Color::White);
        buttonLoginText.setFillColor(navyBlue);
    } else {
        buttonLogin.setFillColor(skyBlue);
        buttonLoginText.setFillColor(navyBlue);
    }
    
    // Signup button hover: cardBlue turns to solid white
    if (buttonSignup.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        buttonSignup.setFillColor(sf::Color::White);
        buttonSignupText.setFillColor(navyBlue);
    } else {
        buttonSignup.setFillColor(sf::Color(0, 110, 245));
        buttonSignupText.setFillColor(sf::Color::White);
    }
}

void LoginWindow::processEvents() {
    sf::Event event;
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }
        else if (event.type == sf::Event::TextEntered) {
            handleTextInput(event.text);
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(*window);

            // Handle Signup button click
            if (buttonSignup.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                if (!isValidUserId(userInput)) {
                    errorMessage.setString("Invalid user ID format!");
                    errorMessage.setPosition((window->getSize().x - errorMessage.getLocalBounds().width) / 2.f, 440.f);
                    return;
                }

                if (SocialNetworkApp::getUserById(userInput) != nullptr) {
                    errorMessage.setString("User ID already exists!");
                    errorMessage.setPosition((window->getSize().x - errorMessage.getLocalBounds().width) / 2.f, 440.f);
                    return;
                }

                // Register new user in central database
                auto newUser = std::make_unique<User>(userInput, userInput);
                SocialNetworkApp::registerUser(std::move(newUser));
                errorMessage.setString("Signup successful! Please login with your ID.");
                errorMessage.setPosition((window->getSize().x - errorMessage.getLocalBounds().width) / 2.f, 440.f);
                userInput.clear();
                userInputText.setString(userInput);
            }

            // Handle Login button click
            if (buttonLogin.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                if (!isValidUserId(userInput)) {
                    errorMessage.setString("Invalid user ID format!");
                    errorMessage.setPosition((window->getSize().x - errorMessage.getLocalBounds().width) / 2.f, 440.f);
                    return;
                }

                if (SocialNetworkApp::getUserById(userInput) == nullptr) {
                    errorMessage.setString("User ID not found! Please signup first.");
                    errorMessage.setPosition((window->getSize().x - errorMessage.getLocalBounds().width) / 2.f, 440.f);
                    return;
                }

                isLoginSuccessful = true;
            }
        }
    }
}

void LoginWindow::handleTextInput(sf::Event::TextEvent event) {
    if (event.unicode == '\b') {  // Backspace
        if (!userInput.empty()) {
            userInput.pop_back();
            userInputText.setString(userInput);
        }
    }
    else if (event.unicode < 128 && userInput.length() < MAX_INPUT_LENGTH) {
        char inputChar = static_cast<char>(event.unicode);
        if (std::isalnum(inputChar) || inputChar == '_') {
            userInput += inputChar;
            userInputText.setString(userInput);
        }
    }
}

void LoginWindow::render() {
    // Windows Background: soft modern cool gray-blue
    window->clear(sf::Color(240, 244, 248));
    updateButtonColors();

    float winWidth = static_cast<float>(window->getSize().x);
    float winHeight = static_cast<float>(window->getSize().y);

    // Draw reference-based central blue card (octagonal shape)
    sf::Vector2f cardSize(400.f, 420.f);
    sf::Vector2f cardPos((winWidth - cardSize.x) / 2.f, (winHeight - cardSize.y) / 2.f);
    sf::Color cardBlue(0, 110, 245);

    // Draw Octagonal Main Card with 5px white border
    UIHelpers::drawOctagon(*window, cardPos, cardSize, 25.f, cardBlue, sf::Color::White, 5.f);

    // Draw Input Field Rounded Box
    UIHelpers::drawRoundedRect(*window, userInputBox.getPosition(), userInputBox.getSize(), 6.f, userInputBox.getFillColor(), sf::Color(100, 180, 255), 1.f);

    // Draw User Silhouette Icon inside the Input Box
    UIHelpers::drawUserSilhouette(*window, userInputBox.getPosition() + sf::Vector2f(15.f, 13.f), sf::Color(130, 180, 230));

    // Draw Login Button Rounded Box
    UIHelpers::drawRoundedRect(*window, buttonLogin.getPosition(), buttonLogin.getSize(), 8.f, buttonLogin.getFillColor());

    // Draw Signup Button Outlined Rounded Box
    UIHelpers::drawRoundedRect(*window, buttonSignup.getPosition(), buttonSignup.getSize(), 8.f, buttonSignup.getFillColor(), sf::Color::White, 1.5f);

    window->draw(title);
    window->draw(userLabel);
    
    // Draw text or placeholder
    if (userInput.empty()) {
        sf::Text placeholderText = userInputText;
        placeholderText.setString("Username / ID");
        placeholderText.setFillColor(sf::Color(130, 180, 230));
        window->draw(placeholderText);
    } else {
        window->draw(userInputText);
    }
    
    window->draw(buttonLoginText);
    window->draw(buttonSignupText);
    window->draw(errorMessage);
    
    window->display();
}

void LoginWindow::run(std::string& userId) {
    isLoginSuccessful = false;
    
    while (window->isOpen() && !isLoginSuccessful) {
        processEvents();
        render();
    }

    // If login was successful, set the userId
    if (isLoginSuccessful) {
        userId = userInput;
    }
}
