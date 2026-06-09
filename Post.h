#pragma once
#include <string>
#include <vector>
#include <SFML/System/Time.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <memory>
#include <ctime>

class Post {
public:
    enum class ActivityType {
        NONE,
        FEELING,
        THINKING_ABOUT,
        MAKING,
        CELEBRATING
    };

    struct Activity {
        ActivityType type;
        std::string value;
    };

    // Constructors
    Post(const std::string& title, const std::string& content, const sf::Time& timestamp);
    Post(const std::string& title, const std::string& content, const sf::Time& timestamp, const std::string& authorId);
    Post(const std::string& title, const std::string& content, const sf::Time& timestamp, const Post* originalPost);
    Post(const Post& other);
    Post& operator=(const Post& other);

    void addLike(const std::string& userId);
    void removeLike(const std::string& userId);
    void addComment(const std::string& comment);
    bool isLikedBy(const std::string& userId) const;
    bool isWithinLast24Hours() const;
    bool isOnThisDay(sf::Time currentDate) const;
    
    // Getters
    size_t getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getContent() const;
    const std::string& getAuthorId() const { return authorId; }
    std::string getTimeString() const;
    size_t getLikes() const;
    const std::vector<std::string>& getLikedBy() const;
    const std::vector<std::string>& getComments() const;
    const Post* getOriginalPost() const;
    const Activity& getActivity() const;
    const sf::Texture* getImage() const;
    const sf::Time& getTimestamp() const;

    // Setters
    void setActivity(ActivityType type, const std::string& value);
    bool setImage(const std::string& imagePath);

private:
    static size_t nextId;
    size_t id;
    std::string title;
    std::string content;
    std::string authorId;
    sf::Time timestamp;
    std::vector<std::string> likes;
    std::vector<std::string> comments;
    Activity activity{ActivityType::NONE, ""};
    const Post* originalPost{nullptr};
    std::unique_ptr<sf::Texture> image;

    static const size_t MAX_LIKES = 10;
    static const size_t MAX_COMMENTS = 10;
};
