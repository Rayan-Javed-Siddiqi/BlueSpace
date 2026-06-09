#pragma once
#include <string>
#include <vector>
#include <memory>
#include <SFML/System.hpp>
#include "Post.h"
#include "Page.h"

class User {
public:
    User(const std::string& id, const std::string& name);

    // Getters
    std::string getId() const;
    std::string getName() const;
    const std::vector<std::string>& getFriends() const;
    const std::vector<std::string>& getLikedPages() const;
    const std::vector<Post>& getPosts() const;
    std::vector<Post>& getPosts() { return posts; }
    const std::vector<std::shared_ptr<Page>>& getCreatedPages() const;

    // Friend management
    bool addFriend(const std::string& friendId);
    bool removeFriend(const std::string& friendId);
    bool isFriend(const std::string& friendId) const;

    // Page management
    bool addLikedPage(const std::string& pageId);
    bool removeLikedPage(const std::string& pageId);
    bool hasLikedPage(const std::string& pageId) const;
    bool createPage(const std::string& title, const std::string& description);

    // Post management
    void createPost(const std::string& title, const std::string& content, const sf::Time& timestamp, Post::ActivityType activityType = Post::ActivityType::NONE, const std::string& activityValue = "");
    void createMemory(const std::string& content, const sf::Time& timestamp, const Post* originalPost);
    void createPostWithActivity(const std::string& content, Post::ActivityType type, const std::string& value);
    std::vector<Post> getPostsFromLast24Hours() const;
    std::vector<Post> getFriendPosts() const;
    std::vector<Post> getFriendPosts(const std::string& friendId) const;
    std::vector<Post> getPagePosts() const;

    // Profile
    void setProfileImage(const std::string& imagePath);
    const sf::Texture* getProfileImage() const;

private:
    std::string id;
    std::string name;
    std::vector<std::string> friends;
    std::vector<std::string> likedPages;
    std::vector<Post> posts;
    std::vector<std::shared_ptr<Page>> createdPages;
    std::unique_ptr<sf::Texture> profileImage;
};
