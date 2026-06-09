#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>

class LoginWindow {
public:
    LoginWindow();  // Keep default constructor for compatibility
    LoginWindow(sf::RenderWindow& existingWindow);  // Add constructor that takes existing window
    ~LoginWindow();  // Add destructor declaration

    // Declare the run function to handle the login/signup process
    void run(std::string& userId);

private:
    void processEvents();
    void render();
    void handleTextInput(sf::Event::TextEvent event);
    void loadUsers();
    void saveUsers();
    void updateButtonColors();
    bool isValidUserId(const std::string& id) const;
    void initializeUI();  // New method to initialize UI elements

    // UI Elements
    sf::RenderWindow* window;  // Change to pointer to support both owned and referenced windows
    bool ownsWindow;          // Flag to track if we own the window
    bool isSignup;            // Flag to check whether we are in login or signup mode
    bool isLoginSuccessful;   // Flag to track login success

    sf::Font font;
    sf::Text title;
    sf::Text userLabel;
    sf::Text userInputText;
    sf::Text buttonLoginText;
    sf::Text buttonSignupText;
    sf::Text errorMessage;
    sf::RectangleShape userInputBox;
    sf::RectangleShape buttonLogin;
    sf::RectangleShape buttonSignup;

    std::string userInput;

    // For simplicity, we are storing users in a static list
    static std::vector<std::string> users;  // List of all signed up users

    // Button colors
    const sf::Color defaultButtonColor{10, 25, 47};
    const sf::Color hoverButtonColor{23, 42, 69};
    
    // Constants
    const size_t MAX_INPUT_LENGTH = 20;
    const std::string USERS_FILE = "users.txt";
};
