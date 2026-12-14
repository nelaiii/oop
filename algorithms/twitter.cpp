#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

// Публикация хранит автора, текст и порядковый номер создания.
struct Tweet {
    int id;
    int userId;
    int time;
};

class Twitter {
    int currentTime;
    unordered_map<int, vector<Tweet>> tweets;
    unordered_map<int, unordered_set<int>> following;

public:
    Twitter() : currentTime(0) {
    }

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({ tweetId, userId, currentTime++ });
    }

    void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }

    vector<int> getNewsFeed(int userId) {
        vector<Tweet> allTweets;

        // В ленту входят публикации самого пользователя.
        for (const Tweet& tweet : tweets[userId]) {
            allTweets.push_back(tweet);
        }

        // Добавляем публикации тех, на кого он подписан.
        for (int followedId : following[userId]) {
            for (const Tweet& tweet : tweets[followedId]) {
                allTweets.push_back(tweet);
            }
        }

        // Сначала идут самые новые публикации.
        sort(allTweets.begin(), allTweets.end(),
             [](const Tweet& first, const Tweet& second) {
                 return first.time > second.time;
             });

        vector<int> result;
        for (int i = 0; i < (int)allTweets.size() && i < 10; i++) {
            result.push_back(allTweets[i].id);
        }

        return result;
    }
};

int main() {
    Twitter twitter;

    twitter.postTweet(1, 101);
    twitter.postTweet(2, 201);
    twitter.follow(1, 2);

    cout << "Лента пользователя 1: ";
    vector<int> feed = twitter.getNewsFeed(1);
    for (int tweetId : feed) {
        cout << tweetId << " ";
    }
    cout << endl;

    twitter.unfollow(1, 2);
    cout << "Лента после отписки: ";
    feed = twitter.getNewsFeed(1);
    for (int tweetId : feed) {
        cout << tweetId << " ";
    }
    cout << endl;

    return 0;
}
