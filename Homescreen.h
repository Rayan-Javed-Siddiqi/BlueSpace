#pragma once
#include <SFML/Graphics.hpp>
#include "User.h"
#include "Post.h"
#include "Page.h"
#include <functional>

class HomeScreen {
public:
    // Add callback type for logout
    using LogoutCallback = std::function<void()>;
    
    // Update constructor to take logout callback
    HomeScreen(User& user, LogoutCallback onLogout);
    void update(sf::RenderWindow& window);
    void display(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);

private:
    // UI State
    enum class ViewState {
        MAIN,           // Main view with all buttons
        FRIEND_POSTS,   // Viewing friend posts
        PAGE_POSTS,     // Viewing page posts
        ADD_FRIEND,     // Adding a friend
        ADD_PAGE,       // Liking a new page
        CREATE_POST,    // Creating a new post
        FRIEND_LIST,    // Viewing friend list
        VIEW_PROFILE,   // Viewing user profile
        CREATE_PAGE,    // Creating a new page
        VIEW_USER_POSTS // Viewing specific user's posts
    };

    ViewState currentState;
    ViewState previousState{ViewState::MAIN};
    std::string inputText;
    std::vector<Post> currentPosts;
    Post* selectedPost;
    bool isAddingComment;
    size_t currentPage;  // For pagination
    std::string selectedUserId;  // For viewing profiles
    std::string pageDescription; // For page creation
    std::string pageName;        // For page creation name
    bool editingDescription;     // Flag to track which page creation field is active

    // For post creation
    std::string postTitle;
    std::string postContent;
    bool editingPostContent;

    // Resources
    sf::Font font;
    User& currentUser;

    // UI Elements - Main Buttons
    sf::RectangleShape buttonFriends;
    sf::RectangleShape buttonPages;
    sf::RectangleShape buttonAddFriend;
    sf::RectangleShape buttonAddPage;
    sf::RectangleShape buttonCreatePost;
    sf::RectangleShape buttonBack;
    sf::RectangleShape buttonViewFriendList;
    sf::RectangleShape buttonProfile;
    sf::RectangleShape buttonNextPage;
    sf::RectangleShape buttonPrevPage;
    sf::RectangleShape buttonCreatePage;    // New button for page creation
    sf::RectangleShape buttonViewPosts;     // New button for viewing user posts
    sf::RectangleShape buttonLogout;        // New button for logging out

    // Friend List Elements
    std::vector<sf::RectangleShape> friendButtons;
    std::vector<sf::Text> friendTexts;
    size_t friendsPerPage;
    size_t currentFriendPage;

    // Profile View Elements
    sf::RectangleShape profileBox;
    sf::Text profileName;
    sf::Text profileId;
    sf::Text profileFriendCount;
    sf::RectangleShape buttonAddRemoveFriend;
    sf::Text textAddRemoveFriend;

    // Text Elements
    sf::Text textWelcome;
    sf::Text textFriends;
    sf::Text textPages;
    sf::Text textAddFriend;
    sf::Text textAddPage;
    sf::Text textCreatePost;
    sf::Text textBack;
    sf::Text textViewFriendList;
    sf::Text textProfile;
    sf::Text textNextPage;
    sf::Text textPrevPage;
    sf::Text textCreatePage;     // New text for page creation
    sf::Text textViewPosts;      // New text for viewing posts
    sf::Text textLogout;         // New text for logout button
    sf::Text inputPrompt;
    sf::Text inputDisplay;
    sf::Text statusMessage;
    sf::Text descriptionPrompt;  // For page description
    sf::Text descriptionDisplay; // For page description

    // Input Elements
    sf::RectangleShape inputBox;

    // Helper Functions
    void handleButtonClick(sf::RenderWindow& window, sf::Vector2f mousePos);
    void handleTextInput(sf::Uint32 unicode);
    bool isWithinButtonBounds(const sf::RectangleShape& button, sf::Vector2f mousePos) const;
    void displayPosts(sf::RenderWindow& window, const std::vector<Post>& posts) const;
    void updateButtonColors(sf::RenderWindow& window) const;
    void drawSidebar(sf::RenderWindow& window) const;
    void resetState();
    void handlePostsViewClick(sf::Vector2f mousePos);

    // View-specific rendering
    void renderMainView(sf::RenderWindow& window) const;
    void renderPostsView(sf::RenderWindow& window) const;
    void renderInputView(sf::RenderWindow& window) const;
    void renderFriendListView(sf::RenderWindow& window);
    void renderProfileView(sf::RenderWindow& window);
    void renderCreatePageView(sf::RenderWindow& window);  // New render function
    void renderCreatePostView(sf::RenderWindow& window);  // New render function

    // Action handlers
    void handleFriendPosts();
    void handlePagePosts();
    void handleAddFriend();
    void handleAddPage();
    void handleCreatePost();
    void handlePostInteraction(Post& post, bool isLike);
    void handleCreatePage();           // New handler for page creation
    void handleViewUserPosts(const std::string& userId); // New handler for viewing user posts
    void submitInput();
    void submitPageCreation();         // New handler for submitting page creation
    void submitPostCreation();         // New handler for submitting post creation
    void clearTempState();
    void changeState(ViewState newState);

    // Friend List Functions
    void handleFriendListView();
    void updateFriendListButtons();
    void handleFriendClick(const std::string& friendId);
    void handleProfileView(const std::string& userId);
    void handleAddRemoveFriend();
    void nextFriendPage();
    void previousFriendPage();

    // Constants
    const float BUTTON_WIDTH = 180.0f;
    const float BUTTON_HEIGHT = 45.0f;
    const sf::Color BUTTON_COLOR = sf::Color(10, 25, 47);
    const sf::Color BUTTON_HOVER_COLOR = sf::Color(23, 42, 69);
    const sf::Color BACKGROUND_COLOR = sf::Color::White;
    const size_t ITEMS_PER_PAGE = 5;  // For pagination

    LogoutCallback logoutCallback;  // Store the callback
};
