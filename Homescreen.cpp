#include "HomeScreen.h"
#include "User.h"
#include "Post.h"
#include "SocialNetworkApp.h"
#include "UIHelpers.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>

HomeScreen::HomeScreen(User& user, LogoutCallback onLogout) 
    : currentUser(user), 
      currentState(ViewState::MAIN), 
      selectedPost(nullptr),
      isAddingComment(false),
      friendsPerPage(5),
      currentFriendPage(0),
      currentPage(0),
      logoutCallback(onLogout) {
    
    if (!font.loadFromFile("Roboto-Black.ttf")) {
        std::cout << "Error loading font in HomeScreen!" << std::endl;
    }

    currentPosts = currentUser.getFriendPosts();

    // Initialize welcome text
    textWelcome.setFont(font);
    textWelcome.setString("Welcome, " + currentUser.getName());
    textWelcome.setCharacterSize(22);
    textWelcome.setFillColor(sf::Color(10, 45, 95)); // Navy Blue
    textWelcome.setStyle(sf::Text::Bold);
    textWelcome.setPosition(260.f, 25.f);

    // Helper to align a standard sidebar navigation button
    auto alignButton = [&](sf::RectangleShape& btn, sf::Text& txt, float x, float y, const std::string& str) {
        float btnW = 200.f;
        float btnH = 38.f;
        btn.setSize(sf::Vector2f(btnW, btnH));
        btn.setPosition(x, y);
        btn.setFillColor(sf::Color::White);
        btn.setOutlineColor(sf::Color(10, 45, 95));
        btn.setOutlineThickness(1.5f);

        txt.setFont(font);
        txt.setString(str);
        txt.setCharacterSize(14);
        txt.setFillColor(sf::Color(10, 45, 95));
        txt.setStyle(sf::Text::Bold);
        // Center text in button
        float tx = btn.getPosition().x + (btnW - txt.getLocalBounds().width) / 2.f - txt.getLocalBounds().left;
        float ty = btn.getPosition().y + (btnH - txt.getLocalBounds().height) / 2.f - txt.getLocalBounds().top;
        txt.setPosition(tx, ty);
    };

    // Setup Vertical Navigation Sidebar Buttons
    float startX = 20.f;
    float startY = 135.f;
    float spacingY = 44.f;

    alignButton(buttonFriends, textFriends, startX, startY, "Friends Feed");
    alignButton(buttonPages, textPages, startX, startY + spacingY, "My Pages");
    alignButton(buttonViewFriendList, textViewFriendList, startX, startY + spacingY * 2.f, "Friend List");
    alignButton(buttonAddFriend, textAddFriend, startX, startY + spacingY * 3.f, "Add Friend");
    alignButton(buttonAddPage, textAddPage, startX, startY + spacingY * 4.f, "Like Page");
    alignButton(buttonCreatePage, textCreatePage, startX, startY + spacingY * 5.f, "Create Page");
    alignButton(buttonCreatePost, textCreatePost, startX, startY + spacingY * 6.f, "Create Post");
    alignButton(buttonProfile, textProfile, startX, startY + spacingY * 7.f, "My Profile");
    alignButton(buttonLogout, textLogout, startX, startY + spacingY * 8.f, "Logout");

    // Helper for navigation and actions
    auto alignNavButton = [&](sf::RectangleShape& btn, sf::Text& txt, float x, float y, float w, float h, const std::string& str) {
        btn.setSize(sf::Vector2f(w, h));
        btn.setPosition(x, y);
        btn.setFillColor(sf::Color::White);
        btn.setOutlineColor(sf::Color(10, 45, 95));
        btn.setOutlineThickness(1.5f);

        txt.setFont(font);
        txt.setString(str);
        txt.setCharacterSize(14);
        txt.setFillColor(sf::Color(10, 45, 95));
        txt.setStyle(sf::Text::Bold);
        
        float tx = btn.getPosition().x + (w - txt.getLocalBounds().width) / 2.f - txt.getLocalBounds().left;
        float ty = btn.getPosition().y + (h - txt.getLocalBounds().height) / 2.f - txt.getLocalBounds().top;
        txt.setPosition(tx, ty);
    };

    // Align navigation buttons to be centered in the content panel at the bottom
    alignNavButton(buttonBack, textBack, 260.f, 20.f, 80.f, 32.f, "Back");
    alignNavButton(buttonPrevPage, textPrevPage, 400.f, 540.f, 100.f, 32.f, "< Prev");
    alignNavButton(buttonNextPage, textNextPage, 540.f, 540.f, 100.f, 32.f, "Next >");

    // Input elements centered on right panel (width 480)
    float inputWidth = 480.f;
    inputBox.setSize(sf::Vector2f(inputWidth, 44.f));
    inputBox.setPosition(280.f, 180.f);
    inputBox.setFillColor(sf::Color(250, 252, 255));
    inputBox.setOutlineColor(sf::Color(10, 45, 95)); // Navy Outline
    inputBox.setOutlineThickness(1.5f);

    inputPrompt.setFont(font);
    inputPrompt.setCharacterSize(16);
    inputPrompt.setFillColor(sf::Color(10, 45, 95));
    inputPrompt.setStyle(sf::Text::Bold);
    inputPrompt.setPosition(280.f, 130.f);

    inputDisplay.setFont(font);
    inputDisplay.setCharacterSize(15);
    inputDisplay.setFillColor(sf::Color::Black);
    inputDisplay.setPosition(292.f, 192.f); // padding inside box

    statusMessage.setFont(font);
    statusMessage.setCharacterSize(14);
    statusMessage.setFillColor(sf::Color(200, 50, 50));
    statusMessage.setPosition(280.f, 240.f);

    descriptionPrompt.setFont(font);
    descriptionPrompt.setCharacterSize(16);
    descriptionPrompt.setFillColor(sf::Color(10, 45, 95));
    descriptionPrompt.setStyle(sf::Text::Bold);
    descriptionPrompt.setPosition(280.f, 275.f);

    descriptionDisplay.setFont(font);
    descriptionDisplay.setCharacterSize(15);
    descriptionDisplay.setFillColor(sf::Color::Black);
    descriptionDisplay.setPosition(292.f, 332.f);

    // Profile View Box
    float profWidth = 480.f;
    float profHeight = 350.f;
    profileBox.setSize(sf::Vector2f(profWidth, profHeight));
    profileBox.setPosition(280.f, 120.f);
    profileBox.setFillColor(sf::Color::White);
    profileBox.setOutlineColor(sf::Color(220, 225, 230));
    profileBox.setOutlineThickness(1.5f);

    profileName.setFont(font);
    profileName.setCharacterSize(24);
    profileName.setFillColor(sf::Color(10, 45, 95));
    profileName.setStyle(sf::Text::Bold);

    profileId.setFont(font);
    profileId.setCharacterSize(15);
    profileId.setFillColor(sf::Color(120, 130, 145));

    profileFriendCount.setFont(font);
    profileFriendCount.setCharacterSize(15);
    profileFriendCount.setFillColor(sf::Color::Black);

    // Profile Screen Buttons
    float profBtnW = 140.f;
    buttonAddRemoveFriend.setSize(sf::Vector2f(profBtnW, 36.f));
    buttonAddRemoveFriend.setFillColor(sf::Color::White);
    buttonAddRemoveFriend.setOutlineColor(sf::Color(10, 45, 95));
    buttonAddRemoveFriend.setOutlineThickness(1.5f);

    textAddRemoveFriend.setFont(font);
    textAddRemoveFriend.setCharacterSize(13);
    textAddRemoveFriend.setFillColor(sf::Color(10, 45, 95));
    textAddRemoveFriend.setStyle(sf::Text::Bold);

    buttonViewPosts.setSize(sf::Vector2f(profBtnW, 36.f));
    buttonViewPosts.setFillColor(sf::Color::White);
    buttonViewPosts.setOutlineColor(sf::Color(10, 45, 95));
    buttonViewPosts.setOutlineThickness(1.5f);

    textViewPosts.setFont(font);
    textViewPosts.setString("View Posts");
    textViewPosts.setCharacterSize(13);
    textViewPosts.setFillColor(sf::Color(10, 45, 95));
    textViewPosts.setStyle(sf::Text::Bold);
}

void HomeScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::TextEntered && 
        (currentState == ViewState::ADD_FRIEND || 
         currentState == ViewState::ADD_PAGE || 
         currentState == ViewState::CREATE_POST || 
         isAddingComment ||
         currentState == ViewState::CREATE_PAGE)) {
        handleTextInput(event.text.unicode);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        handleButtonClick(window, sf::Vector2f(event.mouseButton.x, event.mouseButton.y));
    }
}

void HomeScreen::handleTextInput(sf::Uint32 unicode) {
    if (currentState == ViewState::CREATE_PAGE) {
        std::string& activeBuffer = editingDescription ? pageDescription : pageName;
        if (unicode == '\b') {
            if (!activeBuffer.empty()) {
                activeBuffer.pop_back();
            }
        }
        else if (unicode == '\t') {
            // Tab key cycles active field
            editingDescription = !editingDescription;
            if (editingDescription) {
                statusMessage.setString("Editing Page Description...");
            } else {
                statusMessage.setString("Editing Page Name...");
            }
        }
        else if (unicode == '\r' || unicode == '\n') {
            submitPageCreation();
        }
        else if (unicode < 128 && activeBuffer.length() < 50) {
            activeBuffer += static_cast<char>(unicode);
        }
        
        inputDisplay.setString(pageName);
        descriptionDisplay.setString(pageDescription);
        return;
    }

    if (currentState == ViewState::CREATE_POST && selectedPost == nullptr) {
        std::string& activeBuffer = editingPostContent ? postContent : postTitle;
        if (unicode == '\b') {
            if (!activeBuffer.empty()) {
                activeBuffer.pop_back();
            }
        }
        else if (unicode == '\t') {
            editingPostContent = !editingPostContent;
            statusMessage.setString(editingPostContent ? "Editing Post Content..." : "Editing Post Title...");
        }
        else if (unicode == '\r' || unicode == '\n') {
            submitPostCreation();
        }
        else if (unicode < 128 && activeBuffer.length() < 100) {
            activeBuffer += static_cast<char>(unicode);
        }
        return;
    }

    if (unicode == '\b') {  // Backspace
        if (!inputText.empty()) {
            inputText.pop_back();
            inputDisplay.setString(inputText);
        }
    }
    else if (unicode == '\r' || unicode == '\n') {  // Enter key
        submitInput();
    }
    else if (unicode < 128 && inputText.length() < 80) {  // Regular character input
        inputText += static_cast<char>(unicode);
        inputDisplay.setString(inputText);
    }
}

void HomeScreen::submitInput() {
    if (inputText.empty()) {
        statusMessage.setString("Input cannot be empty!");
        return;
    }

    if (currentState == ViewState::ADD_FRIEND) {
        if (currentUser.isFriend(inputText)) {
            statusMessage.setString("Already friends with " + inputText);
        } else {
            if (SocialNetworkApp::getUserById(inputText) == nullptr) {
                statusMessage.setString("User " + inputText + " does not exist!");
            } else {
                bool success = currentUser.addFriend(inputText);
                if (success) {
                    auto frnd = SocialNetworkApp::getUserById(inputText);
                    if (frnd) frnd->addFriend(currentUser.getId());
                    statusMessage.setString("Friend added successfully!");
                } else {
                    statusMessage.setString("Could not add friend!");
                }
            }
        }
    }
    else if (currentState == ViewState::ADD_PAGE) {
        auto pg = SocialNetworkApp::getPageByIdOrTitle(inputText);
        if (pg == nullptr) {
            statusMessage.setString("Page \"" + inputText + "\" does not exist!");
        } else {
            std::string pageId = pg->getId();
            if (currentUser.hasLikedPage(pageId)) {
                statusMessage.setString("You already like page: " + pg->getTitle());
            } else {
                bool success = currentUser.addLikedPage(pageId);
                if (success) {
                    pg->addLike(currentUser.getId());
                    statusMessage.setString("Page liked successfully!");
                } else {
                    statusMessage.setString("Could not like page!");
                }
            }
        }
    }


    else if (selectedPost && isAddingComment) {
        selectedPost->addComment(currentUser.getName() + ": " + inputText);
        for (auto& p : currentPosts) {
            if (p.getId() == selectedPost->getId()) {
                p.addComment(currentUser.getName() + ": " + inputText);
            }
        }
        statusMessage.setString("Comment added successfully!");
        isAddingComment = false;
        selectedPost = nullptr;
    }

    inputText.clear();
    inputDisplay.setString(inputText);
}

void HomeScreen::update(sf::RenderWindow& window) {
    // Update button colors based on hover
    updateButtonColors(window);
}

void HomeScreen::drawSidebar(sf::RenderWindow& window) const {
    // 1. Draw Sidebar Background
    UIHelpers::drawRoundedRect(window, sf::Vector2f(0.f, 0.f), sf::Vector2f(240.f, 600.f), 0.f, sf::Color(245, 248, 252));
    
    // 2. Draw Divider Line
    sf::RectangleShape divider(sf::Vector2f(2.f, 600.f));
    divider.setPosition(240.f, 0.f);
    divider.setFillColor(sf::Color(225, 230, 238));
    window.draw(divider);

    // 3. Draw App Branding Logo
    sf::Text logoText;
    logoText.setFont(font);
    logoText.setString("SocialNet");
    logoText.setCharacterSize(22);
    logoText.setFillColor(sf::Color(0, 122, 255)); // Vibrant Blue
    logoText.setStyle(sf::Text::Bold);
    logoText.setPosition(25.f, 20.f);
    window.draw(logoText);

    // 4. Draw Current User Badge Card
    sf::Vector2f badgePos(15.f, 60.f);
    sf::Vector2f badgeSize(210.f, 60.f);
    UIHelpers::drawRoundedRect(window, badgePos, badgeSize, 6.f, sf::Color::White, sf::Color(220, 228, 238), 1.f);

    // User initials avatar placeholder circle
    sf::CircleShape avatar(16.f);
    avatar.setFillColor(sf::Color(0, 122, 255));
    avatar.setPosition(25.f, 72.f);
    window.draw(avatar);

    // User initial text inside avatar
    sf::Text avatarText;
    avatarText.setFont(font);
    std::string initial = currentUser.getName().empty() ? "?" : currentUser.getName().substr(0, 1);
    avatarText.setString(initial);
    avatarText.setCharacterSize(14);
    avatarText.setFillColor(sf::Color::White);
    avatarText.setStyle(sf::Text::Bold);
    avatarText.setPosition(
        avatar.getPosition().x + (32.f - avatarText.getLocalBounds().width) / 2.f - avatarText.getLocalBounds().left,
        avatar.getPosition().y + (32.f - avatarText.getLocalBounds().height) / 2.f - avatarText.getLocalBounds().top
    );
    window.draw(avatarText);

    // User name
    sf::Text nameText;
    nameText.setFont(font);
    nameText.setString(currentUser.getName());
    nameText.setCharacterSize(13);
    nameText.setFillColor(sf::Color(10, 45, 95));
    nameText.setStyle(sf::Text::Bold);
    nameText.setPosition(68.f, 70.f);
    window.draw(nameText);

    // User ID handle
    sf::Text idText;
    idText.setFont(font);
    idText.setString("@" + currentUser.getId());
    idText.setCharacterSize(11);
    idText.setFillColor(sf::Color(120, 130, 145));
    idText.setPosition(68.f, 88.f);
    window.draw(idText);

    // 5. Draw 9 sidebar navigation buttons
    auto drawBtn = [&](const sf::RectangleShape& btn, const sf::Text& txt) {
        UIHelpers::drawRoundedRect(window, btn.getPosition(), btn.getSize(), 6.f, btn.getFillColor(), btn.getOutlineColor(), btn.getOutlineThickness());
        window.draw(txt);
    };

    drawBtn(buttonFriends, textFriends);
    drawBtn(buttonPages, textPages);
    drawBtn(buttonViewFriendList, textViewFriendList);
    drawBtn(buttonAddFriend, textAddFriend);
    drawBtn(buttonAddPage, textAddPage);
    drawBtn(buttonCreatePage, textCreatePage);
    drawBtn(buttonCreatePost, textCreatePost);
    drawBtn(buttonProfile, textProfile);
    drawBtn(buttonLogout, textLogout);
}

void HomeScreen::display(sf::RenderWindow& window) {
    // Draw the persistent navigation sidebar
    drawSidebar(window);

    // Draw main content panel background (x = 240 to 800)
    sf::RectangleShape contentBg(sf::Vector2f(560.f, 600.f));
    contentBg.setPosition(240.f, 0.f);
    contentBg.setFillColor(sf::Color::White);
    window.draw(contentBg);

    if (isAddingComment) {
        renderInputView(window);
    } else {
        switch (currentState) {
            case ViewState::MAIN:
                renderMainView(window);
                break;
            case ViewState::FRIEND_POSTS:
            case ViewState::PAGE_POSTS:
                renderPostsView(window);
                break;
            case ViewState::FRIEND_LIST:
                renderFriendListView(window);
                break;
            case ViewState::VIEW_PROFILE:
                renderProfileView(window);
                break;
            case ViewState::CREATE_PAGE:
                renderCreatePageView(window);
                break;
            case ViewState::CREATE_POST:
                if (selectedPost) {
                    renderInputView(window);
                } else {
                    renderCreatePostView(window);
                }
                break;
            case ViewState::VIEW_USER_POSTS:
                renderPostsView(window);
                break;
            default:
                renderInputView(window);
                break;
        }
    }
}

void HomeScreen::renderMainView(sf::RenderWindow& window) const {
    // 1. Draw Welcome Header
    window.draw(textWelcome);

    // 2. Draw "What's on your mind?" Composer Card
    sf::Vector2f compPos(280.f, 90.f);
    sf::Vector2f compSize(480.f, 90.f);
    UIHelpers::drawRoundedRect(window, compPos, compSize, 8.f, sf::Color::White, sf::Color(220, 225, 230), 1.5f);

    // Avatar inside composer
    sf::CircleShape avatar(16.f);
    avatar.setFillColor(sf::Color(0, 122, 255));
    avatar.setPosition(compPos.x + 20.f, compPos.y + 29.f);
    window.draw(avatar);

    sf::Text avatarText;
    avatarText.setFont(font);
    std::string initial = currentUser.getName().empty() ? "?" : currentUser.getName().substr(0, 1);
    avatarText.setString(initial);
    avatarText.setCharacterSize(14);
    avatarText.setFillColor(sf::Color::White);
    avatarText.setStyle(sf::Text::Bold);
    avatarText.setPosition(
        avatar.getPosition().x + (32.f - avatarText.getLocalBounds().width) / 2.f - avatarText.getLocalBounds().left,
        avatar.getPosition().y + (32.f - avatarText.getLocalBounds().height) / 2.f - avatarText.getLocalBounds().top
    );
    window.draw(avatarText);

    // Fake text input container in composer card
    sf::Vector2f fieldPos(compPos.x + 68.f, compPos.y + 25.f);
    sf::Vector2f fieldSize(392.f, 40.f);
    UIHelpers::drawRoundedRect(window, fieldPos, fieldSize, 20.f, sf::Color(240, 244, 248), sf::Color(225, 230, 238), 1.f);

    sf::Text promptText;
    promptText.setFont(font);
    promptText.setString("What's on your mind, " + currentUser.getName() + "?");
    promptText.setCharacterSize(13);
    promptText.setFillColor(sf::Color(120, 130, 145));
    promptText.setPosition(fieldPos.x + 20.f, fieldPos.y + 11.f);
    window.draw(promptText);

    // 3. Draw a unified feed of friends posts below the composer card
    std::vector<Post> feedPosts = currentPosts;
    if (!feedPosts.empty()) {
        // Limit to top 2 posts for spacing using erase
        if (feedPosts.size() > 2) {
            feedPosts.erase(feedPosts.begin() + 2, feedPosts.end());
        }
        displayPosts(window, feedPosts);
    } else {
        // Draw a clean placeholder card
        sf::Vector2f cardPos(280.f, 200.f);
        sf::Vector2f cardSize(480.f, 150.f);
        UIHelpers::drawRoundedRect(window, cardPos, cardSize, 8.f, sf::Color::White, sf::Color(230, 235, 240), 1.f);

        sf::Text placeholderText;
        placeholderText.setFont(font);
        placeholderText.setString("No recent updates in your feed.\nTry adding some friends or liking pages!");
        placeholderText.setCharacterSize(14);
        placeholderText.setFillColor(sf::Color(120, 130, 145));
        placeholderText.setPosition(cardPos.x + 30.f, cardPos.y + 50.f);
        window.draw(placeholderText);
    }
}

void HomeScreen::renderPostsView(sf::RenderWindow& window) const {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);

    // Symmetrically draw pagination buttons under the feed if visible
    if (currentPage > 0) {
        UIHelpers::drawRoundedRect(window, buttonPrevPage.getPosition(), buttonPrevPage.getSize(), 8.f, buttonPrevPage.getFillColor(), sf::Color(10, 45, 95), 1.5f);
        window.draw(textPrevPage);
    }
    if ((currentPage + 1) * ITEMS_PER_PAGE < currentPosts.size()) {
        UIHelpers::drawRoundedRect(window, buttonNextPage.getPosition(), buttonNextPage.getSize(), 8.f, buttonNextPage.getFillColor(), sf::Color(10, 45, 95), 1.5f);
        window.draw(textNextPage);
    }

    displayPosts(window, currentPosts);
}

void HomeScreen::renderInputView(sf::RenderWindow& window) const {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);
    window.draw(inputPrompt);

    // Draw Input Field with soft gray-blue border
    UIHelpers::drawRoundedRect(window, inputBox.getPosition(), inputBox.getSize(), 6.f, inputBox.getFillColor(), sf::Color(220, 225, 230), 1.5f);
    
    window.draw(inputDisplay);
    window.draw(statusMessage);
}

void HomeScreen::handleButtonClick(sf::RenderWindow& window, sf::Vector2f mousePos) {
    // Check Global Sidebar Tab Clicks (intercept them first from any state)
    if (isWithinButtonBounds(buttonLogout, mousePos)) {
        if (logoutCallback) {
            logoutCallback();
        }
        return;
    }
    if (isWithinButtonBounds(buttonFriends, mousePos)) {
        handleFriendPosts();
        return;
    }
    if (isWithinButtonBounds(buttonPages, mousePos)) {
        handlePagePosts();
        return;
    }
    if (isWithinButtonBounds(buttonViewFriendList, mousePos)) {
        handleFriendListView();
        return;
    }
    if (isWithinButtonBounds(buttonAddFriend, mousePos)) {
        handleAddFriend();
        return;
    }
    if (isWithinButtonBounds(buttonAddPage, mousePos)) {
        handleAddPage();
        return;
    }
    if (isWithinButtonBounds(buttonCreatePage, mousePos)) {
        handleCreatePage();
        return;
    }
    if (isWithinButtonBounds(buttonCreatePost, mousePos)) {
        handleCreatePost();
        return;
    }

    if (isWithinButtonBounds(buttonProfile, mousePos)) {
        handleProfileView(currentUser.getId());
        return;
    }

    // Handle Back button click (valid in any view except MAIN)
    if (currentState != ViewState::MAIN && isWithinButtonBounds(buttonBack, mousePos)) {
        resetState();
        return;
    }

    // Now handle state-specific clicks in the content panel
    switch (currentState) {
        case ViewState::MAIN:
            // Composer Box click triggers "Create Post"
            {
                sf::FloatRect composerBounds(280.f, 120.f, 480.f, 100.f);
                if (composerBounds.contains(mousePos.x, mousePos.y)) {
                    handleCreatePost();
                } else {
                    handlePostsViewClick(mousePos);
                }
            }
            break;

        case ViewState::FRIEND_POSTS:
        case ViewState::PAGE_POSTS:
        case ViewState::VIEW_USER_POSTS:
            if (isWithinButtonBounds(buttonNextPage, mousePos)) {
                size_t totalPages = (currentPosts.size() + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
                if (currentPage < totalPages - 1) {
                    currentPage++;
                }
            }
            else if (isWithinButtonBounds(buttonPrevPage, mousePos)) {
                if (currentPage > 0) {
                    currentPage--;
                }
            }
            else {
                handlePostsViewClick(mousePos);
            }
            break;

        case ViewState::FRIEND_LIST:
            if (isWithinButtonBounds(buttonNextPage, mousePos)) {
                nextFriendPage();
            }
            else if (isWithinButtonBounds(buttonPrevPage, mousePos)) {
                previousFriendPage();
            }
            else {
                for (size_t i = 0; i < friendButtons.size(); ++i) {
                    if (isWithinButtonBounds(friendButtons[i], mousePos)) {
                        size_t friendIndex = currentFriendPage * friendsPerPage + i;
                        if (friendIndex < currentUser.getFriends().size()) {
                            handleFriendClick(currentUser.getFriends()[friendIndex]);
                        }
                        break;
                    }
                }
            }
            break;

        case ViewState::VIEW_PROFILE:
            if (isWithinButtonBounds(buttonAddRemoveFriend, mousePos)) {
                if (selectedUserId == currentUser.getId()) {
                    std::string msg = "Name: " + currentUser.getName() + "  |  ID: " + currentUser.getId() + "\nFriends: " + std::to_string(currentUser.getFriends().size()) + "  |  Pages Liked: " + std::to_string(currentUser.getLikedPages().size());
                    statusMessage.setString(msg);
                    statusMessage.setFillColor(sf::Color(10, 45, 95));
                    statusMessage.setPosition(520.f - statusMessage.getLocalBounds().width / 2.f, 345.f);
                } else {
                    handleAddRemoveFriend();
                }
            }
            else if (isWithinButtonBounds(buttonViewPosts, mousePos)) {
                handleViewUserPosts(selectedUserId);
            }
            break;

        case ViewState::CREATE_PAGE:
            {
                sf::FloatRect nameBounds(320.f, 145.f, 400.f, 40.f);
                sf::FloatRect descBounds(320.f, 230.f, 400.f, 100.f);
                sf::FloatRect createBtnBounds(320.f, 350.f, 400.f, 44.f);
                if (nameBounds.contains(mousePos.x, mousePos.y)) {
                    editingDescription = false;
                    statusMessage.setString("Editing Page Name...");
                }
                else if (descBounds.contains(mousePos.x, mousePos.y)) {
                    editingDescription = true;
                    statusMessage.setString("Editing Page Description...");
                }
                else if (createBtnBounds.contains(mousePos.x, mousePos.y)) {
                    submitPageCreation();
                }
            }
            break;

        case ViewState::CREATE_POST:
            if (selectedPost == nullptr) {
                sf::FloatRect titleBounds(320.f, 145.f, 400.f, 40.f);
                sf::FloatRect contentBounds(320.f, 230.f, 400.f, 100.f);
                sf::FloatRect shareBtnBounds(320.f, 350.f, 400.f, 44.f);
                if (titleBounds.contains(mousePos.x, mousePos.y)) {
                    editingPostContent = false;
                    statusMessage.setString("Editing Post Title...");
                }
                else if (contentBounds.contains(mousePos.x, mousePos.y)) {
                    editingPostContent = true;
                    statusMessage.setString("Editing Post Content...");
                }
                else if (shareBtnBounds.contains(mousePos.x, mousePos.y)) {
                    submitPostCreation();
                }
            }
            break;

        default:
            break;
    }
}

void HomeScreen::handlePostsViewClick(sf::Vector2f mousePos) {
    float startY = (currentState == ViewState::MAIN) ? 200.f : 90.f;
    float postWidth = 480.f;
    float postX = 280.f;

    size_t startIndex = 0;
    size_t endIndex = currentPosts.size();

    if (currentState != ViewState::MAIN) {
        startIndex = currentPage * ITEMS_PER_PAGE;
        endIndex = std::min(startIndex + ITEMS_PER_PAGE, currentPosts.size());
    } else {
        endIndex = std::min((size_t)2, currentPosts.size());
    }

    for (size_t i = startIndex; i < endIndex; ++i) {
        Post& post = currentPosts[i];
        bool isMemory = (post.getOriginalPost() != nullptr);
        float boxHeight = isMemory ? 240.f : 140.f;
        float commentsHeight = post.getComments().size() * 36.f;

        sf::FloatRect likeButtonBounds(
            postX + postWidth - 180,
            startY + boxHeight - 32,
            80, 25
        );
        sf::FloatRect commentButtonBounds(
            postX + postWidth - 90,
            startY + boxHeight - 32,
            80, 25
        );

        if (likeButtonBounds.contains(mousePos)) {
            handlePostInteraction(post, true);
            break;
        }
        else if (commentButtonBounds.contains(mousePos)) {
            handlePostInteraction(post, false);
            break;
        }

        startY += boxHeight + commentsHeight + 25;
    }
}

void HomeScreen::handlePostInteraction(Post& post, bool isLike) {
    Post* originalPost = SocialNetworkApp::getPostById(post.getId());
    
    if (isLike) {
        if (originalPost) {
            if (originalPost->isLikedBy(currentUser.getName())) {
                originalPost->removeLike(currentUser.getName());
                post.removeLike(currentUser.getName());
                statusMessage.setString("Post unliked!");
            } else {
                originalPost->addLike(currentUser.getName());
                post.addLike(currentUser.getName());
                statusMessage.setString("Post liked!");
            }
        } else {
            if (post.isLikedBy(currentUser.getName())) {
                post.removeLike(currentUser.getName());
                statusMessage.setString("Post unliked!");
            } else {
                post.addLike(currentUser.getName());
                statusMessage.setString("Post liked!");
            }
        }
    } else {
        selectedPost = originalPost ? originalPost : &post;
        isAddingComment = true;
        inputText.clear();
        inputPrompt.setString("Add a comment:");
        inputDisplay.setString("");
        statusMessage.setString("Type your comment and press Enter");
    }
}

void HomeScreen::resetState() {
    ViewState oldState = currentState;
    clearTempState();
    
    // Logical back navigation
    if (oldState == ViewState::VIEW_USER_POSTS) {
        currentState = ViewState::VIEW_PROFILE;
    }
    else if (oldState == ViewState::VIEW_PROFILE) {
        if (previousState == ViewState::FRIEND_LIST) {
            currentState = ViewState::FRIEND_LIST;
        } else {
            currentState = ViewState::MAIN;
        }
    }
    else {
        currentState = ViewState::MAIN;
    }
}

void HomeScreen::clearTempState() {
    inputText.clear();
    pageName.clear();
    pageDescription.clear();
    postTitle.clear();
    postContent.clear();
    inputDisplay.setString("");
    descriptionDisplay.setString("");
    statusMessage.setString("");
    selectedPost = nullptr;
    isAddingComment = false;
    editingDescription = false;
    editingPostContent = false;
    currentPage = 0;
}

void HomeScreen::changeState(ViewState newState) {
    if (newState != currentState) {
        previousState = currentState;
        currentState = newState;
    }
    clearTempState();
}

void HomeScreen::updateButtonColors(sf::RenderWindow& window) const {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Color navyBlue(10, 45, 95);
    sf::Color activeBlue(0, 122, 255);
    
    auto updateButton = [&](sf::RectangleShape& button, sf::Text& text, bool isActive, bool isSidebarButton = true) {
        if (button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) || isActive) {
            if (isSidebarButton) {
                button.setFillColor(activeBlue);
                button.setOutlineColor(activeBlue);
            } else {
                button.setFillColor(navyBlue);
                button.setOutlineColor(navyBlue);
            }
            text.setFillColor(sf::Color::White);
        } else {
            button.setFillColor(sf::Color::White);
            button.setOutlineColor(navyBlue);
            text.setFillColor(navyBlue);
        }
    };

    updateButton(const_cast<sf::RectangleShape&>(buttonFriends), const_cast<sf::Text&>(textFriends), currentState == ViewState::FRIEND_POSTS);
    updateButton(const_cast<sf::RectangleShape&>(buttonPages), const_cast<sf::Text&>(textPages), currentState == ViewState::PAGE_POSTS);
    updateButton(const_cast<sf::RectangleShape&>(buttonAddFriend), const_cast<sf::Text&>(textAddFriend), currentState == ViewState::ADD_FRIEND);
    updateButton(const_cast<sf::RectangleShape&>(buttonAddPage), const_cast<sf::Text&>(textAddPage), currentState == ViewState::ADD_PAGE);
    updateButton(const_cast<sf::RectangleShape&>(buttonCreatePost), const_cast<sf::Text&>(textCreatePost), currentState == ViewState::CREATE_POST && selectedPost == nullptr);
    updateButton(const_cast<sf::RectangleShape&>(buttonBack), const_cast<sf::Text&>(textBack), false, false);
    updateButton(const_cast<sf::RectangleShape&>(buttonViewFriendList), const_cast<sf::Text&>(textViewFriendList), currentState == ViewState::FRIEND_LIST);
    updateButton(const_cast<sf::RectangleShape&>(buttonProfile), const_cast<sf::Text&>(textProfile), (currentState == ViewState::VIEW_PROFILE && selectedUserId == currentUser.getId()) || currentState == ViewState::VIEW_USER_POSTS);
    updateButton(const_cast<sf::RectangleShape&>(buttonNextPage), const_cast<sf::Text&>(textNextPage), false, false);
    updateButton(const_cast<sf::RectangleShape&>(buttonPrevPage), const_cast<sf::Text&>(textPrevPage), false, false);
    updateButton(const_cast<sf::RectangleShape&>(buttonAddRemoveFriend), const_cast<sf::Text&>(textAddRemoveFriend), false, false);
    updateButton(const_cast<sf::RectangleShape&>(buttonCreatePage), const_cast<sf::Text&>(textCreatePage), currentState == ViewState::CREATE_PAGE);
    updateButton(const_cast<sf::RectangleShape&>(buttonViewPosts), const_cast<sf::Text&>(textViewPosts), false, false);
    updateButton(const_cast<sf::RectangleShape&>(buttonLogout), const_cast<sf::Text&>(textLogout), false);
}

void HomeScreen::displayPosts(sf::RenderWindow& window, const std::vector<Post>& posts) const {
    float startY = (currentState == ViewState::MAIN) ? 200.f : 90.f;
    float postWidth = 480.f;
    float postX = 280.f;
    sf::Color navyBlue(10, 45, 95);
    sf::Color slateBorder(220, 225, 230);
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    size_t startIndex = 0;
    size_t endIndex = posts.size();

    if (currentState != ViewState::MAIN) {
        startIndex = currentPage * ITEMS_PER_PAGE;
        endIndex = std::min(startIndex + ITEMS_PER_PAGE, posts.size());
    } else {
        endIndex = std::min((size_t)2, posts.size());
    }

    for (size_t i = startIndex; i < endIndex; ++i) {
        const auto& post = posts[i];
        bool isMemory = (post.getOriginalPost() != nullptr);
        float boxHeight = isMemory ? 240.f : 140.f;

        // Post background box with rounded corners and light gray border
        UIHelpers::drawRoundedRect(window, sf::Vector2f(postX, startY), sf::Vector2f(postWidth, boxHeight), 8.f, sf::Color::White, slateBorder, 1.5f);

        if (isMemory) {
            const Post* orig = post.getOriginalPost();
            
            std::string authorName = post.getAuthorId();
            User* auth = SocialNetworkApp::getUserById(post.getAuthorId());
            if (auth) authorName = auth->getName();

            sf::Text memHeader;
            memHeader.setFont(font);
            memHeader.setString("~~~ " + authorName + " shared a memory ~~~ ..." + post.getTimeString());
            memHeader.setCharacterSize(14);
            memHeader.setFillColor(sf::Color(220, 50, 50)); 
            memHeader.setStyle(sf::Text::Bold);
            memHeader.setPosition(postX + 15, startY + 10);
            window.draw(memHeader);

            sf::Text memCaption;
            memCaption.setFont(font);
            memCaption.setString(post.getContent()); 
            memCaption.setCharacterSize(15);
            memCaption.setFillColor(navyBlue);
            memCaption.setPosition(postX + 15, startY + 30);
            window.draw(memCaption);

            int yearDiff = 2;
            time_t postTime = post.getTimestamp().asSeconds();
            time_t origTime = orig->getTimestamp().asSeconds();
            std::tm postTm, origTm;
            #ifdef _WIN32
            localtime_s(&postTm, &postTime);
            localtime_s(&origTm, &origTime);
            #else
            localtime_r(&postTime, &postTm);
            localtime_r(&origTime, &origTm);
            #endif
            yearDiff = postTm.tm_year - origTm.tm_year;

            // Nested Original Post Box with rounded corners
            UIHelpers::drawRoundedRect(window, sf::Vector2f(postX + 15.f, startY + 60.f), sf::Vector2f(postWidth - 30.f, 130.f), 6.f, sf::Color(250, 252, 255), sf::Color(210, 220, 230), 1.f);

            sf::Text yearsAgoText;
            yearsAgoText.setFont(font);
            yearsAgoText.setString("(" + std::to_string(yearDiff) + " Years Ago)");
            yearsAgoText.setCharacterSize(13);
            yearsAgoText.setFillColor(sf::Color(120, 130, 150));
            yearsAgoText.setPosition(postX + 30.f, startY + 68.f);
            window.draw(yearsAgoText);

            std::string origAuthor = orig->getAuthorId();
            User* origU = SocialNetworkApp::getUserById(orig->getAuthorId());
            if (origU) origAuthor = origU->getName();
            
            std::string activityStr = "";
            if (orig->getActivity().type != Post::ActivityType::NONE) {
                switch (orig->getActivity().type) {
                    case Post::ActivityType::FEELING: activityStr = " is feeling " + orig->getActivity().value; break;
                    case Post::ActivityType::THINKING_ABOUT: activityStr = " is thinking about " + orig->getActivity().value; break;
                    case Post::ActivityType::MAKING: activityStr = " is making " + orig->getActivity().value; break;
                    case Post::ActivityType::CELEBRATING: activityStr = " is Celebrating " + orig->getActivity().value; break;
                    default: break;
                }
            }

            sf::Text origHeader;
            origHeader.setFont(font);
            origHeader.setString("--- " + origAuthor + activityStr);
            origHeader.setCharacterSize(14);
            origHeader.setFillColor(navyBlue);
            origHeader.setStyle(sf::Text::Bold);
            origHeader.setPosition(postX + 30.f, startY + 88.f);
            window.draw(origHeader);

            sf::Text origContent;
            origContent.setFont(font);
            origContent.setString(orig->getContent());
            origContent.setCharacterSize(14);
            origContent.setFillColor(sf::Color(50, 50, 50));
            origContent.setPosition(postX + 30.f, startY + 108.f);
            window.draw(origContent);

            if (!orig->getComments().empty()) {
                sf::Text origComm;
                origComm.setFont(font);
                origComm.setString(orig->getComments()[0]); 
                origComm.setCharacterSize(12);
                origComm.setFillColor(sf::Color(100, 110, 120));
                origComm.setPosition(postX + 40.f, startY + 160.f);
                window.draw(origComm);
            }

        } else {
            std::string authorName = post.getAuthorId();
            User* auth = SocialNetworkApp::getUserById(post.getAuthorId());
            if (auth) {
                authorName = auth->getName();
            } else {
                Page* pg = SocialNetworkApp::getPageById(post.getAuthorId());
                if (pg) authorName = pg->getTitle();
            }

            sf::Text titleText;
            titleText.setFont(font);
            titleText.setString(post.getTitle());
            titleText.setCharacterSize(16);
            titleText.setFillColor(navyBlue);
            titleText.setStyle(sf::Text::Bold);
            titleText.setPosition(postX + 15.f, startY + 15.f);
            window.draw(titleText);

            sf::Text contentText;
            contentText.setFont(font);
            contentText.setString(post.getContent());
            contentText.setCharacterSize(14);
            contentText.setFillColor(sf::Color::Black);
            contentText.setPosition(postX + 15.f, startY + 42.f);
            window.draw(contentText);

            sf::Text createdByText;
            createdByText.setFont(font);
            createdByText.setString("Created by: " + authorName + "  |  " + post.getTimeString());
            createdByText.setCharacterSize(12);
            createdByText.setFillColor(sf::Color(120, 130, 140));
            createdByText.setPosition(postX + 15.f, startY + 75.f);
            window.draw(createdByText);
        }

        sf::Text likeText;
        likeText.setFont(font);
        likeText.setString(std::to_string(post.getLikes()) + " Likes");
        likeText.setCharacterSize(13);
        likeText.setFillColor(sf::Color(70, 130, 180));
        likeText.setPosition(postX + 15, startY + boxHeight - 30);
        window.draw(likeText);

        auto drawActionBtn = [&](sf::Vector2f pos, sf::Vector2f sz, const std::string& label) {
            sf::FloatRect bounds(pos, sz);
            bool isHovered = bounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
            sf::Color fillCol = isHovered ? navyBlue : sf::Color::White;
            sf::Color textCol = isHovered ? sf::Color::White : navyBlue;
            
            UIHelpers::drawRoundedRect(window, pos, sz, 6.f, fillCol, navyBlue, 1.2f);
            
            sf::Text text;
            text.setFont(font);
            text.setString(label);
            text.setCharacterSize(13);
            text.setFillColor(textCol);
            text.setStyle(sf::Text::Bold);
            text.setPosition(
                pos.x + (sz.x - text.getLocalBounds().width) / 2.f - text.getLocalBounds().left,
                pos.y + (sz.y - text.getLocalBounds().height) / 2.f - text.getLocalBounds().top
            );
            window.draw(text);
        };

        drawActionBtn(sf::Vector2f(postX + postWidth - 180.f, startY + boxHeight - 32.f), sf::Vector2f(80.f, 25.f), "Like");
        drawActionBtn(sf::Vector2f(postX + postWidth - 90.f, startY + boxHeight - 32.f), sf::Vector2f(80.f, 25.f), "Comment");

        // Display comments below the box
        float commentY = startY + boxHeight + 8;
        for (const auto& comment : post.getComments()) {
            UIHelpers::drawRoundedRect(window, sf::Vector2f(postX + 10.f, commentY), sf::Vector2f(postWidth - 20.f, 30.f), 4.f, sf::Color(245, 247, 250), sf::Color(230, 235, 240), 1.f);

            sf::Text commentText;
            commentText.setFont(font);
            commentText.setString(comment);
            commentText.setCharacterSize(13);
            commentText.setFillColor(sf::Color::Black);
            commentText.setPosition(postX + 20.f, commentY + 6);
            window.draw(commentText);

            commentY += 36;
        }

        startY += boxHeight + post.getComments().size() * 36.f + 25;
    }
}

bool HomeScreen::isWithinButtonBounds(const sf::RectangleShape& button, sf::Vector2f mousePos) const {
    return button.getGlobalBounds().contains(mousePos);
}

void HomeScreen::handleFriendListView() {
    currentState = ViewState::FRIEND_LIST;
    currentFriendPage = 0;
    updateFriendListButtons();
}

void HomeScreen::updateFriendListButtons() {
    friendButtons.clear();
    friendTexts.clear();

    const auto& friends = currentUser.getFriends();
    size_t startIndex = currentFriendPage * friendsPerPage;
    size_t endIndex = std::min(startIndex + friendsPerPage, friends.size());

    float startY = 100.f;
    float btnW = 440.f;
    float btnH = 38.f;
    float spacing = btnH + 15.f;

    for (size_t i = startIndex; i < endIndex; ++i) {
        sf::RectangleShape button(sf::Vector2f(btnW, btnH));
        button.setPosition(300.f, startY + (i - startIndex) * spacing);
        button.setFillColor(sf::Color::White);
        button.setOutlineColor(sf::Color(10, 45, 95));
        button.setOutlineThickness(1.5f);
        friendButtons.push_back(button);

        sf::Text text;
        text.setFont(font);
        text.setString(friends[i]);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color(10, 45, 95));
        text.setStyle(sf::Text::Bold);
        // Center text
        float tx = button.getPosition().x + (btnW - text.getLocalBounds().width) / 2.f - text.getLocalBounds().left;
        float ty = button.getPosition().y + (btnH - text.getLocalBounds().height) / 2.f - text.getLocalBounds().top;
        text.setPosition(tx, ty);
        friendTexts.push_back(text);
    }
}

void HomeScreen::handleFriendClick(const std::string& friendId) {
    handleProfileView(friendId);
}

void HomeScreen::handleProfileView(const std::string& userId) {
    changeState(ViewState::VIEW_PROFILE);
    selectedUserId = userId;

    std::string displayName = userId;
    size_t friendCount = 0;
    User* usr = SocialNetworkApp::getUserById(userId);
    if (usr) {
        displayName = usr->getName();
        friendCount = usr->getFriends().size();
    }

    profileName.setString(displayName);
    profileId.setString("@" + userId);
    profileFriendCount.setString("Friends Count: " + std::to_string(friendCount));

    float boxCenterX = 520.f;
    
    profileName.setPosition(boxCenterX - profileName.getLocalBounds().width / 2.f, 150.f);
    profileId.setPosition(boxCenterX - profileId.getLocalBounds().width / 2.f, 195.f);
    profileFriendCount.setPosition(boxCenterX - profileFriendCount.getLocalBounds().width / 2.f, 230.f);

    float btnW = 140.f;
    float btnSpacing = 15.f;
    float btnY = 280.f;

    float totalBtnW = btnW * 2.f + btnSpacing;
    float startBtnX = boxCenterX - totalBtnW / 2.f;

    buttonAddRemoveFriend.setPosition(startBtnX, btnY);
    buttonViewPosts.setPosition(startBtnX + btnW + btnSpacing, btnY);

    if (userId == currentUser.getId()) {
        buttonAddRemoveFriend.setFillColor(sf::Color(220, 225, 230));
        buttonAddRemoveFriend.setOutlineColor(sf::Color(180, 185, 190));
        textAddRemoveFriend.setString("My Account");
        textAddRemoveFriend.setFillColor(sf::Color(120, 130, 145));
    } else {
        buttonAddRemoveFriend.setFillColor(sf::Color::White);
        buttonAddRemoveFriend.setOutlineColor(sf::Color(10, 45, 95));
        if (currentUser.isFriend(userId)) {
            textAddRemoveFriend.setString("Remove Friend");
        } else {
            textAddRemoveFriend.setString("Add Friend");
        }
        textAddRemoveFriend.setFillColor(sf::Color(10, 45, 95));
    }

    buttonViewPosts.setFillColor(sf::Color::White);
    buttonViewPosts.setOutlineColor(sf::Color(10, 45, 95));

    textAddRemoveFriend.setPosition(
        buttonAddRemoveFriend.getPosition().x + (btnW - textAddRemoveFriend.getLocalBounds().width) / 2.f - textAddRemoveFriend.getLocalBounds().left,
        buttonAddRemoveFriend.getPosition().y + (36.f - textAddRemoveFriend.getLocalBounds().height) / 2.f - textAddRemoveFriend.getLocalBounds().top
    );

    textViewPosts.setPosition(
        buttonViewPosts.getPosition().x + (btnW - textViewPosts.getLocalBounds().width) / 2.f - textViewPosts.getLocalBounds().left,
        buttonViewPosts.getPosition().y + (36.f - textViewPosts.getLocalBounds().height) / 2.f - textViewPosts.getLocalBounds().top
    );

    if (usr) {
        currentPosts = usr->getPosts();
    } else {
        currentPosts.clear();
    }
    
    std::sort(currentPosts.begin(), currentPosts.end(), [](const Post& a, const Post& b) {
        return a.getTimestamp() > b.getTimestamp();
    });

    if (userId == currentUser.getId()) {
        std::string msg = "Name: " + currentUser.getName() + "  |  ID: " + currentUser.getId() + "\nFriends: " + std::to_string(currentUser.getFriends().size()) + "  |  Pages Liked: " + std::to_string(currentUser.getLikedPages().size());
        statusMessage.setString(msg);
        statusMessage.setFillColor(sf::Color(10, 45, 95));
    } else {
        statusMessage.setString("");
    }
    statusMessage.setPosition(boxCenterX - statusMessage.getLocalBounds().width / 2.f, 345.f);
}

void HomeScreen::handleAddRemoveFriend() {
    if (selectedUserId == currentUser.getId()) {
        // Handle edit profile functionality
        return;
    }

    if (currentUser.isFriend(selectedUserId)) {
        if (currentUser.removeFriend(selectedUserId)) {
            textAddRemoveFriend.setString("Add Friend");
            statusMessage.setString("Friend removed successfully!");
        }
    } else {
        if (currentUser.addFriend(selectedUserId)) {
            textAddRemoveFriend.setString("Remove Friend");
            statusMessage.setString("Friend added successfully!");
        }
    }
}

void HomeScreen::nextFriendPage() {
    size_t totalPages = (currentUser.getFriends().size() + friendsPerPage - 1) / friendsPerPage;
    if (currentFriendPage < totalPages - 1) {
        currentFriendPage++;
        updateFriendListButtons();
    }
}

void HomeScreen::previousFriendPage() {
    if (currentFriendPage > 0) {
        currentFriendPage--;
        updateFriendListButtons();
    }
}

void HomeScreen::renderFriendListView(sf::RenderWindow& window) {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);

    sf::Text title;
    title.setFont(font);
    title.setString("Friend List");
    title.setCharacterSize(22);
    title.setFillColor(sf::Color(10, 45, 95));
    title.setStyle(sf::Text::Bold);
    title.setPosition(520.f - title.getLocalBounds().width / 2.f, 40.f);
    window.draw(title);

    for (size_t i = 0; i < friendButtons.size(); ++i) {
        UIHelpers::drawRoundedRect(window, friendButtons[i].getPosition(), friendButtons[i].getSize(), 6.f, friendButtons[i].getFillColor(), friendButtons[i].getOutlineColor(), friendButtons[i].getOutlineThickness());
        window.draw(friendTexts[i]);
    }

    if (currentUser.getFriends().size() > friendsPerPage) {
        if (currentFriendPage > 0) {
            UIHelpers::drawRoundedRect(window, buttonPrevPage.getPosition(), buttonPrevPage.getSize(), 8.f, buttonPrevPage.getFillColor(), sf::Color(10, 45, 95), 1.5f);
            window.draw(textPrevPage);
        }
        if ((currentFriendPage + 1) * friendsPerPage < currentUser.getFriends().size()) {
            UIHelpers::drawRoundedRect(window, buttonNextPage.getPosition(), buttonNextPage.getSize(), 8.f, buttonNextPage.getFillColor(), sf::Color(10, 45, 95), 1.5f);
            window.draw(textNextPage);
        }
    }
}

void HomeScreen::renderProfileView(sf::RenderWindow& window) {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);

    // Profile Card background
    UIHelpers::drawRoundedRect(window, profileBox.getPosition(), profileBox.getSize(), 10.f, sf::Color::White, sf::Color(220, 225, 230), 1.5f);
    
    window.draw(profileName);
    window.draw(profileId);
    window.draw(profileFriendCount);

    UIHelpers::drawRoundedRect(window, buttonAddRemoveFriend.getPosition(), buttonAddRemoveFriend.getSize(), 6.f, buttonAddRemoveFriend.getFillColor(), buttonAddRemoveFriend.getOutlineColor(), buttonAddRemoveFriend.getOutlineThickness());
    window.draw(textAddRemoveFriend);

    UIHelpers::drawRoundedRect(window, buttonViewPosts.getPosition(), buttonViewPosts.getSize(), 6.f, buttonViewPosts.getFillColor(), buttonViewPosts.getOutlineColor(), buttonViewPosts.getOutlineThickness());
    window.draw(textViewPosts);

    window.draw(statusMessage);
}

void HomeScreen::handleCreatePage() {
    changeState(ViewState::CREATE_PAGE);
    editingDescription = false;
    inputPrompt.setString("Enter Page Name:");
    descriptionPrompt.setString("Enter Page Description:");
    statusMessage.setString("Click fields to edit (or Tab). Press Enter to create.");
    pageName.clear();
    pageDescription.clear();
    inputDisplay.setString("");
    descriptionDisplay.setString("");
}

void HomeScreen::handleViewUserPosts(const std::string& userId) {
    changeState(ViewState::VIEW_USER_POSTS);
    currentPosts.clear();
    
    User* usr = SocialNetworkApp::getUserById(userId);
    if (usr) {
        currentPosts = usr->getPosts();
    }

    std::sort(currentPosts.begin(), currentPosts.end(), [](const Post& a, const Post& b) {
        return a.getTimestamp() > b.getTimestamp();
    });

    if (currentPosts.empty()) {
        statusMessage.setString("No posts to display");
    } else {
        statusMessage.setString("Viewing posts from " + userId);
    }
}

void HomeScreen::renderCreatePageView(sf::RenderWindow& window) {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);

    // Title / Title Box
    sf::Text promptT;
    promptT.setFont(font);
    promptT.setString("Page Name:");
    promptT.setCharacterSize(16);
    promptT.setFillColor(sf::Color(10, 45, 95));
    promptT.setStyle(sf::Text::Bold);
    promptT.setPosition(320.f, 120.f);
    window.draw(promptT);

    sf::RectangleShape nameBox;
    nameBox.setSize(sf::Vector2f(400.f, 40.f));
    nameBox.setPosition(320.f, 145.f);
    nameBox.setFillColor(sf::Color(250, 252, 255));
    sf::Color nameBorder = editingDescription ? sf::Color(220, 225, 230) : sf::Color(0, 122, 255);
    UIHelpers::drawRoundedRect(window, nameBox.getPosition(), nameBox.getSize(), 6.f, nameBox.getFillColor(), nameBorder, 1.5f);

    sf::Text displayName;
    displayName.setFont(font);
    displayName.setString(pageName);
    displayName.setCharacterSize(15);
    displayName.setFillColor(sf::Color::Black);
    displayName.setPosition(332.f, 155.f);
    window.draw(displayName);

    // Description / Description Box
    sf::Text promptD;
    promptD.setFont(font);
    promptD.setString("Page Description:");
    promptD.setCharacterSize(16);
    promptD.setFillColor(sf::Color(10, 45, 95));
    promptD.setStyle(sf::Text::Bold);
    promptD.setPosition(320.f, 205.f);
    window.draw(promptD);

    sf::RectangleShape descBox;
    descBox.setSize(sf::Vector2f(400.f, 100.f));
    descBox.setPosition(320.f, 230.f);
    descBox.setFillColor(sf::Color(250, 252, 255));
    sf::Color descBorder = editingDescription ? sf::Color(0, 122, 255) : sf::Color(220, 225, 230);
    UIHelpers::drawRoundedRect(window, descBox.getPosition(), descBox.getSize(), 6.f, descBox.getFillColor(), descBorder, 1.5f);

    sf::Text displayDesc;
    displayDesc.setFont(font);
    displayDesc.setString(pageDescription);
    displayDesc.setCharacterSize(15);
    displayDesc.setFillColor(sf::Color::Black);
    displayDesc.setPosition(332.f, 240.f);
    window.draw(displayDesc);

    // Create Page Button
    sf::RectangleShape createBtn;
    createBtn.setSize(sf::Vector2f(400.f, 44.f));
    createBtn.setPosition(320.f, 350.f);
    
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool isHovered = createBtn.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    createBtn.setFillColor(isHovered ? sf::Color(10, 45, 95) : sf::Color::White);
    createBtn.setOutlineColor(sf::Color(10, 45, 95));
    createBtn.setOutlineThickness(1.5f);
    UIHelpers::drawRoundedRect(window, createBtn.getPosition(), createBtn.getSize(), 8.f, createBtn.getFillColor(), createBtn.getOutlineColor(), createBtn.getOutlineThickness());

    sf::Text createTxt;
    createTxt.setFont(font);
    createTxt.setString("Create Page");
    createTxt.setCharacterSize(15);
    createTxt.setFillColor(isHovered ? sf::Color::White : sf::Color(10, 45, 95));
    createTxt.setStyle(sf::Text::Bold);
    createTxt.setPosition(
        createBtn.getPosition().x + (400.f - createTxt.getLocalBounds().width) / 2.f - createTxt.getLocalBounds().left,
        createBtn.getPosition().y + (44.f - createTxt.getLocalBounds().height) / 2.f - createTxt.getLocalBounds().top
    );
    window.draw(createTxt);

    // Status Message
    statusMessage.setPosition(320.f, 415.f);
    window.draw(statusMessage);

    // Instructions
    sf::Text instructions;
    instructions.setFont(font);
    instructions.setString("Click fields to edit (or Tab to cycle)\nPress Enter or click Create Page to submit");
    instructions.setCharacterSize(14);
    instructions.setFillColor(sf::Color(120, 130, 145));
    instructions.setPosition(320.f, 455.f);
    window.draw(instructions);
}

void HomeScreen::renderCreatePostView(sf::RenderWindow& window) {
    UIHelpers::drawRoundedRect(window, buttonBack.getPosition(), buttonBack.getSize(), 8.f, buttonBack.getFillColor(), sf::Color(10, 45, 95), 1.5f);
    window.draw(textBack);

    // Title / Title Box
    sf::Text promptT;
    promptT.setFont(font);
    promptT.setString("Post Title:");
    promptT.setCharacterSize(16);
    promptT.setFillColor(sf::Color(10, 45, 95));
    promptT.setStyle(sf::Text::Bold);
    promptT.setPosition(320.f, 120.f);
    window.draw(promptT);

    sf::RectangleShape titleBox;
    titleBox.setSize(sf::Vector2f(400.f, 40.f));
    titleBox.setPosition(320.f, 145.f);
    titleBox.setFillColor(sf::Color(250, 252, 255));
    sf::Color titleBorder = editingPostContent ? sf::Color(220, 225, 230) : sf::Color(0, 122, 255);
    UIHelpers::drawRoundedRect(window, titleBox.getPosition(), titleBox.getSize(), 6.f, titleBox.getFillColor(), titleBorder, 1.5f);

    sf::Text displayT;
    displayT.setFont(font);
    displayT.setString(postTitle);
    displayT.setCharacterSize(15);
    displayT.setFillColor(sf::Color::Black);
    displayT.setPosition(332.f, 155.f);
    window.draw(displayT);

    // Content / Content Box
    sf::Text promptC;
    promptC.setFont(font);
    promptC.setString("Post Content:");
    promptC.setCharacterSize(16);
    promptC.setFillColor(sf::Color(10, 45, 95));
    promptC.setStyle(sf::Text::Bold);
    promptC.setPosition(320.f, 205.f);
    window.draw(promptC);

    sf::RectangleShape contentBox;
    contentBox.setSize(sf::Vector2f(400.f, 100.f));
    contentBox.setPosition(320.f, 230.f);
    contentBox.setFillColor(sf::Color(250, 252, 255));
    sf::Color contentBorder = editingPostContent ? sf::Color(0, 122, 255) : sf::Color(220, 225, 230);
    UIHelpers::drawRoundedRect(window, contentBox.getPosition(), contentBox.getSize(), 6.f, contentBox.getFillColor(), contentBorder, 1.5f);

    sf::Text displayC;
    displayC.setFont(font);
    displayC.setString(postContent);
    displayC.setCharacterSize(15);
    displayC.setFillColor(sf::Color::Black);
    displayC.setPosition(332.f, 240.f);
    window.draw(displayC);

    // Share Post Button
    sf::RectangleShape shareBtn;
    shareBtn.setSize(sf::Vector2f(400.f, 44.f));
    shareBtn.setPosition(320.f, 350.f);
    
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool isHovered = shareBtn.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    shareBtn.setFillColor(isHovered ? sf::Color(10, 45, 95) : sf::Color::White);
    shareBtn.setOutlineColor(sf::Color(10, 45, 95));
    shareBtn.setOutlineThickness(1.5f);
    UIHelpers::drawRoundedRect(window, shareBtn.getPosition(), shareBtn.getSize(), 8.f, shareBtn.getFillColor(), shareBtn.getOutlineColor(), shareBtn.getOutlineThickness());

    sf::Text shareTxt;
    shareTxt.setFont(font);
    shareTxt.setString("Share Post");
    shareTxt.setCharacterSize(15);
    shareTxt.setFillColor(isHovered ? sf::Color::White : sf::Color(10, 45, 95));
    shareTxt.setStyle(sf::Text::Bold);
    shareTxt.setPosition(
        shareBtn.getPosition().x + (400.f - shareTxt.getLocalBounds().width) / 2.f - shareTxt.getLocalBounds().left,
        shareBtn.getPosition().y + (44.f - shareTxt.getLocalBounds().height) / 2.f - shareTxt.getLocalBounds().top
    );
    window.draw(shareTxt);

    // Status Message
    statusMessage.setPosition(320.f, 415.f);
    window.draw(statusMessage);

    // Instructions
    sf::Text instructions;
    instructions.setFont(font);
    instructions.setString("Click fields to edit (or Tab to cycle)\nPress Enter or click Share Post to submit");
    instructions.setCharacterSize(14);
    instructions.setFillColor(sf::Color(120, 130, 145));
    instructions.setPosition(320.f, 455.f);
    window.draw(instructions);
}

void HomeScreen::submitPageCreation() {
    if (pageName.empty()) {
        statusMessage.setString("Page name cannot be empty!");
        return;
    }

    if (pageDescription.empty()) {
        statusMessage.setString("Please enter a page description!");
        return;
    }

    if (currentUser.createPage(pageName, pageDescription)) {
        statusMessage.setString("Page created successfully!");
        resetState();
    } else {
        statusMessage.setString("Failed to create page. Page might already exist.");
    }
}

void HomeScreen::submitPostCreation() {
    if (postTitle.empty()) {
        statusMessage.setString("Post title cannot be empty!");
        return;
    }

    if (postContent.empty()) {
        statusMessage.setString("Post content cannot be empty!");
        return;
    }

    currentUser.createPost(postTitle, postContent, SocialNetworkApp::getSystemDate());
    statusMessage.setString("Post created successfully!");
    resetState();
}

void HomeScreen::handleFriendPosts() {
    changeState(ViewState::FRIEND_POSTS);
    currentPosts = currentUser.getFriendPosts();
    if (currentPosts.empty()) {
        statusMessage.setString("No friend posts from the last 24 hours");
    } else {
        statusMessage.setString("Showing friend posts from last 24 hours");
    }
    inputPrompt.setString("Friend Posts:");
}

void HomeScreen::handlePagePosts() {
    changeState(ViewState::PAGE_POSTS);
    currentPosts = currentUser.getPagePosts();
    
    if (currentPosts.empty()) {
        statusMessage.setString("No page posts from the last 24 hours");
    } else {
        statusMessage.setString("Showing page posts from last 24 hours");
    }
    inputPrompt.setString("Page Posts:");
}



void HomeScreen::handleAddFriend() {
    changeState(ViewState::ADD_FRIEND);
    inputPrompt.setString("Enter Friend's User ID:");
    statusMessage.setString("Type a user ID and press Enter to add friend");
}

void HomeScreen::handleAddPage() {
    changeState(ViewState::ADD_PAGE);
    inputPrompt.setString("Enter Page Name to Like:");
    statusMessage.setString("Type a page name and press Enter to like it");
}

void HomeScreen::handleCreatePost() {
    changeState(ViewState::CREATE_POST);
    editingPostContent = false;
    inputPrompt.setString("Enter Post Title:");
    descriptionPrompt.setString("Enter Post Content:");
    statusMessage.setString("Click fields to edit. Press Enter to share.");
}


