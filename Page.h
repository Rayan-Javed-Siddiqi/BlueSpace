#pragma once
#include <string>
#include <vector>
#include "Post.h"

class Page {
public:
    Page(const std::string& id, const std::string& title, const std::string& ownerId);

    // Getters
    std::string getId() const;
    std::string getTitle() const;
    std::string getOwnerId() const;
    size_t getLikeCount() const;
    const std::vector<std::string>& getLikedBy() const;
    const std::vector<Post>& getPosts() const;
    std::vector<Post>& getPosts() { return posts; }
    std::vector<Post> getPostsFromLast24Hours() const;

    // Page management
    void addLike(const std::string& userId);
    void removeLike(const std::string& userId);
    bool isLikedBy(const std::string& userId) const;
    void createPost(const std::string& title, const std::string& content, const sf::Time& timestamp, Post::ActivityType activityType = Post::ActivityType::NONE, const std::string& activityValue = "");
    void createMemory(const std::string& content, const sf::Time& timestamp, const Post* originalPost);

private:
    std::string id;
    std::string title;
    std::string ownerId;
    std::vector<std::string> likedBy;
    std::vector<Post> posts;
}; 