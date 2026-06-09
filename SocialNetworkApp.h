#pragma once
#include <SFML/Graphics.hpp>
#include "User.h"
#include "Post.h"
#include "HomeScreen.h"
#include "LoginWindow.h"
#include <map>
#include <memory>
#include <string>

class SocialNetworkApp {
public:
    SocialNetworkApp();  // Updated constructor
    void run();  // Main function to run the app

    static sf::Time getSystemDate();
    static void setSystemDate(sf::Time date);

    static User* getUserById(const std::string& id);
    static Page* getPageById(const std::string& id);
    static Page* getPageByIdOrTitle(const std::string& input);
    static void registerUser(std::shared_ptr<User> user);
    static void registerPage(std::shared_ptr<Page> page);
    static void clearDatabase();
    static Post* getPostById(size_t id);
    static Post* getPostById(const std::string& idStr);

private:
    static sf::Time systemDate;
    static std::map<std::string, std::shared_ptr<User>> usersDatabase;
    static std::map<std::string, std::shared_ptr<Page>> pagesDatabase;

    void processEvents();  // Function to process events (like user input)
    void update();
    void render();         // Function to render the current screen
    void handleLogout();   // Method to handle logout
    void switchToLoginScreen();  // Method to switch back to login screen
    void switchToHomeScreen(const std::string& userId);  // Method to switch to home screen
    void initializeDatabase();                           // Initialize the static database with standard dataset

    sf::RenderWindow window;
    sf::Font font;
    User* currentUser{nullptr};
    std::unique_ptr<HomeScreen> homeScreen;
    std::unique_ptr<LoginWindow> loginWindow;
    bool isLoggedIn;
};
