#include "Page.h"
#include <algorithm>
#include <ctime>

Page::Page(const std::string& id, const std::string& title, const std::string& ownerId)
    : id(id), title(title), ownerId(ownerId) {
}

std::string Page::getId() const {
    return id;
}

std::string Page::getTitle() const {
    return title;
}

std::string Page::getOwnerId() const {
    return ownerId;
}

size_t Page::getLikeCount() const {
    return likedBy.size();
}

const std::vector<std::string>& Page::getLikedBy() const {
    return likedBy;
}

const std::vector<Post>& Page::getPosts() const {
    return posts;
}

std::vector<Post> Page::getPostsFromLast24Hours() const {
    std::vector<Post> recentPosts;
    for (const auto& post : posts) {
        if (post.isWithinLast24Hours()) {
            recentPosts.push_back(post);
        }
    }
    return recentPosts;
}

void Page::addLike(const std::string& userId) {
    if (!isLikedBy(userId)) {
        likedBy.push_back(userId);
    }
}

void Page::removeLike(const std::string& userId) {
    auto it = std::find(likedBy.begin(), likedBy.end(), userId);
    if (it != likedBy.end()) {
        likedBy.erase(it);
    }
}

bool Page::isLikedBy(const std::string& userId) const {
    return std::find(likedBy.begin(), likedBy.end(), userId) != likedBy.end();
}

void Page::createPost(const std::string& title, const std::string& content, const sf::Time& timestamp, Post::ActivityType activityType, const std::string& activityValue) {
    Post post(title, content, timestamp, ownerId);
    if (activityType != Post::ActivityType::NONE) {
        post.setActivity(activityType, activityValue);
    }
    posts.push_back(post);
}

void Page::createMemory(const std::string& content, const sf::Time& timestamp, const Post* originalPost) {
    posts.emplace_back("Memory", content, timestamp, originalPost);
} 