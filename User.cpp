#include "User.h"
#include <SFML/System.hpp>
#include "Post.h"
#include "SocialNetworkApp.h"
#include <algorithm>
#include <ctime>

User::User(const std::string& id, const std::string& name)
    : id(id), name(name) {
}

// Friend management
bool User::addFriend(const std::string& friendId) {
    if (!isFriend(friendId)) {
        friends.push_back(friendId);
        return true;
    }
    return false;
}

bool User::removeFriend(const std::string& friendId) {
    auto it = std::find(friends.begin(), friends.end(), friendId);
    if (it != friends.end()) {
        friends.erase(it);
        return true;
    }
    return false;
}

bool User::isFriend(const std::string& userId) const {
    return std::find(friends.begin(), friends.end(), userId) != friends.end();
}

const std::vector<std::string>& User::getFriends() const {
    return friends;
}

// Page management
bool User::addLikedPage(const std::string& pageId) {
    if (!hasLikedPage(pageId)) {
        likedPages.push_back(pageId);
        return true;
    }
    return false;
}

bool User::removeLikedPage(const std::string& pageId) {
    auto it = std::find(likedPages.begin(), likedPages.end(), pageId);
    if (it != likedPages.end()) {
        likedPages.erase(it);
        return true;
    }
    return false;
}

bool User::hasLikedPage(const std::string& pageId) const {
    return std::find(likedPages.begin(), likedPages.end(), pageId) != likedPages.end();
}

const std::vector<std::string>& User::getLikedPages() const {
    return likedPages;
}

bool User::createPage(const std::string& title, const std::string& description) {
    // Check if page already exists
    for (const auto& page : createdPages) {
        if (page->getTitle() == title) {
            return false;
        }
    }

    // Create new page
    std::string pageId = id + "_page_" + std::to_string(createdPages.size() + 1);
    auto newPage = std::make_shared<Page>(pageId, title, id);
    
    // Add initial post with description
    newPage->createPost("Welcome to " + title, description, SocialNetworkApp::getSystemDate());
    
    createdPages.push_back(newPage);
    
    // Register page in the app's global database
    SocialNetworkApp::registerPage(newPage);
    return true;
}

const std::vector<std::shared_ptr<Page>>& User::getCreatedPages() const {
    return createdPages;
}

// Post management
void User::createPost(const std::string& title, const std::string& content, const sf::Time& timestamp, Post::ActivityType activityType, const std::string& activityValue) {
    Post post(title, content, timestamp, id);
    if (activityType != Post::ActivityType::NONE) {
        post.setActivity(activityType, activityValue);
    }
    posts.push_back(post);
}

void User::createMemory(const std::string& content, const sf::Time& timestamp, const Post* originalPost) {
    posts.emplace_back("Memory", content, timestamp, originalPost);
}

void User::createPostWithActivity(const std::string& content, Post::ActivityType type, const std::string& value) {
    std::string title = "Activity Post";
    if (type == Post::ActivityType::FEELING) title = "Feeling " + value;
    else if (type == Post::ActivityType::THINKING_ABOUT) title = "Thinking About " + value;
    else if (type == Post::ActivityType::MAKING) title = "Making " + value;
    else if (type == Post::ActivityType::CELEBRATING) title = "Celebrating " + value;

    Post post(title, content, SocialNetworkApp::getSystemDate(), id);
    post.setActivity(type, value);
    posts.push_back(post);
}

const std::vector<Post>& User::getPosts() const {
    return posts;
}

std::vector<Post> User::getPostsFromLast24Hours() const {
    std::vector<Post> recentPosts;
    for (const auto& post : posts) {
        if (post.isWithinLast24Hours()) {
            recentPosts.push_back(post);
        }
    }
    return recentPosts;
}

std::vector<Post> User::getFriendPosts() const {
    std::vector<Post> allFriendPosts;
    
    // Get posts from all friends
    for (const auto& friendId : friends) {
        User* frnd = SocialNetworkApp::getUserById(friendId);
        if (frnd) {
            for (const auto& post : frnd->getPosts()) {
                if (post.isWithinLast24Hours()) {
                    allFriendPosts.push_back(post);
                }
            }
        }
    }
    
    // Sort posts by timestamp (newest first)
    std::sort(allFriendPosts.begin(), allFriendPosts.end(),
        [](const Post& a, const Post& b) {
            return a.getTimestamp() > b.getTimestamp();
        });
    
    return allFriendPosts;
}

std::vector<Post> User::getFriendPosts(const std::string& friendId) const {
    std::vector<Post> friendPosts;
    if (isFriend(friendId)) {
        User* frnd = SocialNetworkApp::getUserById(friendId);
        if (frnd) {
            friendPosts = frnd->getPosts();
        }
    }
    
    // Sort posts by timestamp (newest first)
    std::sort(friendPosts.begin(), friendPosts.end(),
        [](const Post& a, const Post& b) {
            return a.getTimestamp() > b.getTimestamp();
        });
        
    return friendPosts;
}

std::vector<Post> User::getPagePosts() const {
    std::vector<Post> allPagePosts;
    
    // Get posts from liked pages
    for (const auto& pageId : likedPages) {
        Page* pg = SocialNetworkApp::getPageById(pageId);
        if (pg) {
            for (const auto& post : pg->getPosts()) {
                if (post.isWithinLast24Hours()) {
                    allPagePosts.push_back(post);
                }
            }
        }
    }
    
    // Get posts from created pages
    for (const auto& page : createdPages) {
        for (const auto& post : page->getPosts()) {
            if (post.isWithinLast24Hours()) {
                allPagePosts.push_back(post);
            }
        }
    }
    
    // Sort posts by timestamp (newest first)
    std::sort(allPagePosts.begin(), allPagePosts.end(),
        [](const Post& a, const Post& b) {
            return a.getTimestamp() > b.getTimestamp();
        });
    
    return allPagePosts;
}

// Profile
std::string User::getId() const {
    return id;
}

std::string User::getName() const {
    return name;
}

void User::setProfileImage(const std::string& imagePath) {
    profileImage = std::make_unique<sf::Texture>();
    if (!profileImage->loadFromFile(imagePath)) {
        profileImage.reset();
    }
}

const sf::Texture* User::getProfileImage() const {
    return profileImage.get();
}
