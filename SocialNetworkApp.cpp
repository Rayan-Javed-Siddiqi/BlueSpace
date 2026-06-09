#include "SocialNetworkApp.h"
#include "Post.h"
#include "User.h"
#include "HomeScreen.h"
#include "LoginWindow.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

sf::Time SocialNetworkApp::systemDate = sf::seconds(1510704000); // 15/11/2017
std::map<std::string, std::shared_ptr<User>> SocialNetworkApp::usersDatabase;
std::map<std::string, std::shared_ptr<Page>> SocialNetworkApp::pagesDatabase;

sf::Time SocialNetworkApp::getSystemDate() {
    return systemDate;
}

void SocialNetworkApp::setSystemDate(sf::Time date) {
    systemDate = date;
}

User* SocialNetworkApp::getUserById(const std::string& id) {
    auto it = usersDatabase.find(id);
    if (it != usersDatabase.end()) {
        return it->second.get();
    }
    return nullptr;
}

Page* SocialNetworkApp::getPageById(const std::string& id) {
    auto it = pagesDatabase.find(id);
    if (it != pagesDatabase.end()) {
        return it->second.get();
    }
    return nullptr;
}

Page* SocialNetworkApp::getPageByIdOrTitle(const std::string& input) {
    auto pg = getPageById(input);
    if (pg) return pg;

    std::string lowerInput = input;
    std::transform(lowerInput.begin(), lowerInput.end(), lowerInput.begin(), [](unsigned char c) { return std::tolower(c); });

    for (auto& pair : pagesDatabase) {
        std::string lowerTitle = pair.second->getTitle();
        std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), [](unsigned char c) { return std::tolower(c); });

        std::string lowerId = pair.first;
        std::transform(lowerId.begin(), lowerId.end(), lowerId.begin(), [](unsigned char c) { return std::tolower(c); });

        if (lowerTitle == lowerInput || lowerId == lowerInput) {
            return pair.second.get();
        }
    }
    return nullptr;
}

void SocialNetworkApp::registerUser(std::shared_ptr<User> user) {
    if (user) {
        usersDatabase[user->getId()] = user;
    }
}

void SocialNetworkApp::registerPage(std::shared_ptr<Page> page) {
    if (page) {
        pagesDatabase[page->getId()] = page;
    }
}

void SocialNetworkApp::clearDatabase() {
    usersDatabase.clear();
    pagesDatabase.clear();
}

Post* SocialNetworkApp::getPostById(size_t id) {
    for (auto& pair : usersDatabase) {
        for (auto& post : pair.second->getPosts()) {
            if (post.getId() == id) {
                return &post;
            }
        }
    }
    for (auto& pair : pagesDatabase) {
        for (auto& post : pair.second->getPosts()) {
            if (post.getId() == id) {
                return &post;
            }
        }
    }
    return nullptr;
}

Post* SocialNetworkApp::getPostById(const std::string& idStr) {
    std::string cleanId = idStr;
    if (cleanId.length() > 4 && 
        (cleanId.substr(0, 4) == "post" || cleanId.substr(0, 4) == "POST" || cleanId.substr(0, 4) == "Post")) {
        cleanId = cleanId.substr(4);
    }
    try {
        size_t id = std::stoull(cleanId);
        return getPostById(id);
    } catch (...) {
        return nullptr;
    }
}

SocialNetworkApp::SocialNetworkApp()
    : window(sf::VideoMode(800, 600), "Social Network"), 
      isLoggedIn(false) {
    
    // Set frame rate limit to reduce unnecessary rendering
    window.setFramerateLimit(60);
    
    if (!font.loadFromFile("Roboto-Black.ttf")) {
        std::cout << "Error loading font in SocialNetworkApp!" << std::endl;
    }

    // Populate static database with required PDF dataset
    initializeDatabase();

    // Create login window
    loginWindow = std::make_unique<LoginWindow>();
}

void SocialNetworkApp::handleLogout() {
    isLoggedIn = false;
    currentUser = nullptr;
    homeScreen.reset();
    switchToLoginScreen();
}

void SocialNetworkApp::switchToLoginScreen() {
    window.setTitle("Social Network - Login");
    std::string userId;
    loginWindow = std::make_unique<LoginWindow>(window);
    loginWindow->run(userId);

    if (!userId.empty()) {
        switchToHomeScreen(userId);
    } else {
        window.close();  // Close if login was cancelled
    }
}

void SocialNetworkApp::switchToHomeScreen(const std::string& userId) {
    window.setTitle("Social Network - Home");
    currentUser = getUserById(userId);
    if (!currentUser) {
        // Fallback: register new user if they don't exist
        auto newUser = std::make_shared<User>(userId, userId);
        currentUser = newUser.get();
        registerUser(newUser);
    }
    homeScreen = std::make_unique<HomeScreen>(*currentUser, [this]() { handleLogout(); });
    isLoggedIn = true;
}

void SocialNetworkApp::run() {
    switchToLoginScreen();  // Start with login screen
    
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void SocialNetworkApp::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
            
        // Pass events to current screen
        if (isLoggedIn && homeScreen) {
            homeScreen->handleEvent(event, window);
        }
    }
}

void SocialNetworkApp::update() {
    if (isLoggedIn && homeScreen) {
        homeScreen->update(window);
    }
}

void SocialNetworkApp::render() {
    window.clear(sf::Color(245, 247, 250));  // Clean soft off-white background
    
    if (isLoggedIn && homeScreen) {
        homeScreen->display(window);
    }
    
    window.display();
}

void SocialNetworkApp::initializeDatabase() {
    clearDatabase();

    // 1. Register Users
    registerUser(std::make_shared<User>("u1", "Ghias"));
    registerUser(std::make_shared<User>("u2", "Amna Akram"));
    registerUser(std::make_shared<User>("u3", "Waheed Khan"));
    registerUser(std::make_shared<User>("u4", "Burhan Tahir"));
    registerUser(std::make_shared<User>("u5", "Saad Ali"));
    registerUser(std::make_shared<User>("u6", "Nimra Batool"));
    registerUser(std::make_shared<User>("u7", "Abdullah Nadeem"));
    registerUser(std::make_shared<User>("u8", "Kashif"));
    registerUser(std::make_shared<User>("u9", "Zain"));
    registerUser(std::make_shared<User>("u10", "Bilal"));
    registerUser(std::make_shared<User>("u11", "Ahsan Ali"));
    registerUser(std::make_shared<User>("u12", "Ali Ahmed"));

    // 2. Register Pages
    registerPage(std::make_shared<Page>("P1", "Food Fusion", "u1"));
    registerPage(std::make_shared<Page>("P2", "Al Jazeera English", "u2"));
    registerPage(std::make_shared<Page>("P5", "Rumi Quotes", "u3"));
    registerPage(std::make_shared<Page>("P9", "BBC News", "u4"));

    // 3. Establish Friendships (mutual)
    auto addMutualFriend = [](const std::string& id1, const std::string& id2) {
        auto u1 = getUserById(id1);
        auto u2 = getUserById(id2);
        if (u1 && u2) {
            u1->addFriend(id2);
            u2->addFriend(id1);
        }
    };
    addMutualFriend("u7", "u3");
    addMutualFriend("u7", "u11");
    addMutualFriend("u7", "u12");
    
    // Additional friendships to support comments in PDF
    addMutualFriend("u2", "u3");  // Amna Akram & Waheed Khan
    addMutualFriend("u11", "u5"); // Ahsan Ali & Saad Ali
    addMutualFriend("u11", "u6"); // Ahsan Ali & Nimra Batool

    // 4. Establish Page Likes
    auto likePage = [](const std::string& userId, const std::string& pageId) {
        auto usr = getUserById(userId);
        auto pg = getPageById(pageId);
        if (usr && pg) {
            usr->addLikedPage(pageId);
            pg->addLike(userId);
        }
    };
    likePage("u7", "P1");
    likePage("u7", "P2");
    likePage("u7", "P5");
    likePage("u7", "P9");

    likePage("u2", "P1");
    likePage("u3", "P1");
    likePage("u4", "P1");

    // 5. Create Posts in EXACT SEQUENCE to generate IDs 1 to 10
    sf::Time t_sys = systemDate;

    // Post 1: Food Fusion (P1) is making Halwa Puri (Date: 10/11/2017)
    auto p1 = getPageById("P1");
    if (p1) {
        p1->createPost("Halwa Puri Recipe", "Sunday Special Breakfast for our followers...", sf::seconds(1510272000), Post::ActivityType::MAKING, "Halwa Puri");
    }

    // Post 2: Abdullah Nadeem (u7) is Celebrating a birthday of Father (Date: 14/10/2017)
    auto u7 = getUserById("u7");
    if (u7) {
        u7->createPost("Father's Birthday", "Happy Birthday to my dear Father", sf::seconds(1507939200), Post::ActivityType::CELEBRATING, "a birthday");
        auto& p = u7->getPosts().back();
        p.addComment("Ahsan Ali: Happy Birthday Uncle");
    }

    // Post 3: Waheed Khan (u3) is feeling excited: "OOP Project Started Yayy..." (Date: 15/11/2017, 1 hour before sys)
    auto u3 = getUserById("u3");
    if (u3) {
        u3->createPost("Project Start", "OOP Project Started Yayy...", t_sys - sf::seconds(3600), Post::ActivityType::FEELING, "excited");
        auto& p = u3->getPosts().back();
        p.addComment("Amna Akram: Best of Luck");
        p.addComment("Abdullah Nadeem: Interesting");
    }

    // Post 4: Ali Ahmed (u12) shared "Waiting for Result" (Date: 14/11/2017, 12 hours before sys)
    auto u12 = getUserById("u12");
    if (u12) {
        u12->createPost("Result Anxiety", "Waiting for Result", t_sys - sf::seconds(12 * 3600));
    }

    // Post 5: Food Fusion (P1) is making Kashmiri Chai (Pink Tea): "Try this at home..." (Date: 14/11/2017, 10 hours before sys)
    if (p1) {
        p1->createPost("Kashmiri Chai Recipe", "Try this at home...", t_sys - sf::seconds(10 * 3600), Post::ActivityType::MAKING, "Kashmiri Chai (Pink Tea)");
        auto& p = p1->getPosts().back();
        p.addLike("u2");
        p.addLike("P1");
        p.addLike("u3");
        p.addLike("u4");
        p.addComment("Food Fusion: Followers please try this recipe and give your feedback");
        p.addComment("Amna Akram: Yummy");
        p.addComment("Ahsan Ali: One pink tea for me");
    }

    // Post 6: Al Jazeera English (P2) shared "Oil drilling..." (Date: 14/11/2017, 14 hours before sys)
    auto p2 = getPageById("P2");
    if (p2) {
        p2->createPost("Oil Drilling Alaska", "Oil drilling in Alaska's indigenous communities is on the table again.", t_sys - sf::seconds(14 * 3600));
    }

    // Post 7: Rumi Quotes (P5) shared "Be free..." (Date: 14/11/2017, 16 hours before sys)
    auto p5 = getPageById("P5");
    if (p5) {
        p5->createPost("Rumi Wisdom", "Be free of possessing things - Rumi", t_sys - sf::seconds(16 * 3600));
        auto& p = p5->getPosts().back();
        p.addComment("Ali Ahmed: Rumi is great");
    }

    // Post 8: Abdullah Nadeem (u7) is Celebrating a birthday of Mom: "Happy Birthday to my dear Mom" (Date: 14/11/2017, 18 hours before sys)
    if (u7) {
        u7->createPost("Mom's Birthday", "Happy Birthday to my dear Mom", t_sys - sf::seconds(18 * 3600), Post::ActivityType::CELEBRATING, "a birthday");
        auto& p = u7->getPosts().back();
        p.addComment("Waheed Khan: Happy Birthday Aunty");
    }

    // Post 9: Ahsan Ali (u11) shared "Waiting for Weekend" (Date: 14/11/2017, 20 hours before sys)
    auto u11 = getUserById("u11");
    if (u11) {
        u11->createPost("Weekend Plans", "Waiting for Weekend", t_sys - sf::seconds(20 * 3600));
        auto& p = u11->getPosts().back();
        p.addComment("Saad Ali: Any plans for Get Together?");
        p.addComment("Abdullah Nadeem: Yes BBQ");
        p.addComment("Nimra Batool: Lunch Buffet please");
    }

    // Post 10: Abdullah Nadeem (u7) is Celebrating Success (Date: 15/11/2015)
    if (u7) {
        u7->createPost("Academic Success", "Got D in toughest subject… Thanks God I am Pass finally…", sf::seconds(1447545600), Post::ActivityType::CELEBRATING, "Success");
        auto& p = u7->getPosts().back();
        p.addComment("Ahsan Ali: Celebrations???");
    }
}