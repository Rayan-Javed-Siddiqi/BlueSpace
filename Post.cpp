#include "Post.h"
#include "SocialNetworkApp.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>

size_t Post::nextId = 1;

Post::Post(const std::string& title, const std::string& content, const sf::Time& timestamp)
    : id(nextId++), title(title), content(content), timestamp(timestamp) {
}

Post::Post(const std::string& title, const std::string& content, const sf::Time& timestamp, const std::string& authorId)
    : id(nextId++), title(title), content(content), timestamp(timestamp), authorId(authorId) {
}

Post::Post(const std::string& title, const std::string& content, const sf::Time& timestamp, const Post* originalPost)
    : id(nextId++), title(title), content(content), timestamp(timestamp), originalPost(originalPost) {
}

Post::Post(const Post& other)
    : id(other.id),
      title(other.title),
      content(other.content),
      authorId(other.authorId),
      timestamp(other.timestamp),
      likes(other.likes),
      comments(other.comments),
      activity(other.activity),
      originalPost(other.originalPost) {
    if (other.image) {
        image = std::make_unique<sf::Texture>(*other.image);
    }
}

Post& Post::operator=(const Post& other) {
    if (this != &other) {
        id = other.id;
        title = other.title;
        content = other.content;
        authorId = other.authorId;
        timestamp = other.timestamp;
        likes = other.likes;
        comments = other.comments;
        activity = other.activity;
        originalPost = other.originalPost;
        
        if (other.image) {
            image = std::make_unique<sf::Texture>(*other.image);
        } else {
            image.reset();
        }
    }
    return *this;
}

std::string Post::getContent() const {
    std::string result = content;
    
    // Add activity if present
    if (activity.type != ActivityType::NONE) {
        std::string activityStr;
        switch (activity.type) {
            case ActivityType::FEELING:
                activityStr = "is feeling " + activity.value;
                break;
            case ActivityType::THINKING_ABOUT:
                activityStr = "is thinking about " + activity.value;
                break;
            case ActivityType::MAKING:
                activityStr = "is making " + activity.value;
                break;
            case ActivityType::CELEBRATING:
                activityStr = "is celebrating " + activity.value;
                break;
            default:
                break;
        }
        if (!activityStr.empty()) {
            result = activityStr + "\n" + result;
        }
    }

    // Add memory reference if this is a memory
    if (originalPost) {
        result += "\n[Memory from: " + originalPost->getTimeString() + "]";
    }

    return result;
}

std::string Post::getTimeString() const {
    time_t time = timestamp.asSeconds();
    std::tm timeInfo;
#ifdef _WIN32
    localtime_s(&timeInfo, &time);
#else
    localtime_r(&time, &timeInfo);
#endif
    
    std::stringstream ss;
    ss << std::put_time(&timeInfo, "%d %B %Y");
    return ss.str();
}

void Post::addLike(const std::string& userId) {
    if (likes.size() < MAX_LIKES && !isLikedBy(userId)) {
        likes.push_back(userId);
    }
}

void Post::removeLike(const std::string& userId) {
    auto it = std::find(likes.begin(), likes.end(), userId);
    if (it != likes.end()) {
        likes.erase(it);
    }
}

bool Post::isLikedBy(const std::string& userId) const {
    return std::find(likes.begin(), likes.end(), userId) != likes.end();
}

size_t Post::getLikes() const {
    return likes.size();
}

void Post::addComment(const std::string& comment) {
    if (comments.size() < MAX_COMMENTS) {
        comments.push_back(comment);
    }
}

const std::vector<std::string>& Post::getComments() const {
    return comments;
}

bool Post::isWithinLast24Hours() const {
    sf::Time now = SocialNetworkApp::getSystemDate();
    double difference = now.asSeconds() - timestamp.asSeconds();
    return difference >= 0 && difference <= 24 * 60 * 60;
}

bool Post::isOnThisDay(sf::Time currentDate) const {
    time_t postTime = timestamp.asSeconds();
    time_t currTime = currentDate.asSeconds();
    std::tm postTm, currTm;
    #ifdef _WIN32
    localtime_s(&postTm, &postTime);
    localtime_s(&currTm, &currTime);
    #else
    localtime_r(&postTime, &postTm);
    localtime_r(&currTime, &currTm);
    #endif
    // Same day and month, but from a previous year
    return postTm.tm_mday == currTm.tm_mday && postTm.tm_mon == currTm.tm_mon && postTm.tm_year < currTm.tm_year;
}

const sf::Time& Post::getTimestamp() const {
    return timestamp;
}

const std::vector<std::string>& Post::getLikedBy() const {
    return likes;
}

const Post* Post::getOriginalPost() const {
    return originalPost;
}

const Post::Activity& Post::getActivity() const {
    return activity;
}

const sf::Texture* Post::getImage() const {
    return image.get();
}

void Post::setActivity(ActivityType type, const std::string& value) {
    activity.type = type;
    activity.value = value;
}

bool Post::setImage(const std::string& imagePath) {
    image = std::make_unique<sf::Texture>();
    return image->loadFromFile(imagePath);
}
