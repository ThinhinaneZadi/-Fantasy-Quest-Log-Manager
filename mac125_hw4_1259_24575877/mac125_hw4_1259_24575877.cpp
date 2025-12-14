/*
Name: Thinhinane Zadi
CUNY ID: ********
*/

#include <iostream>
#include <string>
#include <list>
#include <exception>

using namespace std;

// ============================================================
// Part 1: Inheritance & Polymorphism
// ============================================================

// ---------------------- Base Class --------------------------
class Quest {
protected:
    int id;
    string title;
    int baseReward;

public:
    Quest(int id, const string& title, int baseReward);
    virtual ~Quest() {}

    int getId() const;

    virtual void printInfo() const = 0;
    virtual int calculateReward() const = 0;
};

// ---------------------- MainQuest ---------------------------
class MainQuest : public Quest {
private:
    int storyImportance;

public:
    MainQuest(int id, const string& title, int baseReward, int storyImportance);

    void printInfo() const override;
    int calculateReward() const override;
};

// ---------------------- SideQuest ---------------------------
class SideQuest : public Quest {
private:
    int difficulty;

public:
    SideQuest(int id, const string& title, int baseReward, int difficulty);

    void printInfo() const override;
    int calculateReward() const override;
};

// ---------------------- DailyQuest --------------------------
class DailyQuest : public Quest {
private:
    int repeatCount;

public:
    DailyQuest(int id, const string& title, int baseReward, int repeatCount);

    void printInfo() const override;
    int calculateReward() const override;
};


// ============================================================
// Part 2: Templates, Exceptions, STL list, Iterators
// ============================================================

// ---------------------- Custom Exception ---------------------
class QuestNotFoundException : public exception {
private:
    string message;

public:
    QuestNotFoundException(const string& msg);
    const char* what() const noexcept override;
};

// ---------------------- Template: Find Quest -----------------
template <typename Iter>
Quest* findQuestById(Iter begin, Iter end, int id) {
    for (Iter it = begin; it != end; ++it) {
        if ((*it)->getId() == id) {
            return *it;
        }
    }
    throw QuestNotFoundException("Quest with id " + to_string(id) + " not found");
}

// ---------------------- Template: Print List -----------------
template <typename T>
void printList(const std::list<T*>& lst, const std::string& header) {
    std::cout << header << "\n";
    std::cout << "----------------------------------------\n";

    for (auto it = lst.begin(); it != lst.end(); ++it) {
        (*it)->printInfo();
        std::cout << "----------------------------------------\n";
    }
}

// ============================================================
// Function Definitions (REQUIRED)
// ============================================================

// ---------- Quest ----------
Quest::Quest(int id, const string& title, int baseReward)
    : id(id), title(title), baseReward(baseReward) {
}

int Quest::getId() const {
    return id;
}

// ---------- MainQuest ----------
MainQuest::MainQuest(int id, const string& title, int baseReward, int storyImportance)
    : Quest(id, title, baseReward), storyImportance(storyImportance) {
}

int MainQuest::calculateReward() const {
    // example: 500 + 9*50 = 950, 400 + 8*50 = 800
    return baseReward + storyImportance * 50;
}

void MainQuest::printInfo() const {
    cout << "[Main Quest]\n";
    cout << "   ID: " << id << "\n";
    cout << "   Title: " << title << "\n";
    cout << "   Base Reward: " << baseReward << " gold\n";
    cout << "   Story Importance: " << storyImportance << "\n";
    cout << "   Total Reward: " << calculateReward() << " gold\n";
}

// ---------- SideQuest ----------
SideQuest::SideQuest(int id, const string& title, int baseReward, int difficulty)
    : Quest(id, title, baseReward), difficulty(difficulty) {
}

int SideQuest::calculateReward() const {
    // example: 100 + 3*20 = 160, 150 + 4*20 = 230
    return baseReward + difficulty * 20;
}

void SideQuest::printInfo() const {
    cout << "[Side Quest]\n";
    cout << "   ID: " << id << "\n";
    cout << "   Title: " << title << "\n";
    cout << "   Base Reward: " << baseReward << " gold\n";
    cout << "   Difficulty: " << difficulty << "\n";
    cout << "   Total Reward: " << calculateReward() << " gold\n";
}

// ---------- DailyQuest ----------
DailyQuest::DailyQuest(int id, const string& title, int baseReward, int repeatCount)
    : Quest(id, title, baseReward), repeatCount(repeatCount) {
}

int DailyQuest::calculateReward() const {
    //  example: 50 + 5*5 = 75
    return baseReward + repeatCount * 5;
}

void DailyQuest::printInfo() const {
    cout << "[Daily Quest]\n";
    cout << "   ID: " << id << "\n";
    cout << "   Title: " << title << "\n";
    cout << "   Base Reward: " << baseReward << " gold\n";
    cout << "   Times Completed Before: " << repeatCount << "\n";
    cout << "   Total Reward: " << calculateReward() << " gold\n";
}

// ---------- QuestNotFoundException ----------
QuestNotFoundException::QuestNotFoundException(const string& msg)
    : message(msg) {
}

const char* QuestNotFoundException::what() const noexcept {
    return message.c_str();
}


// ============================================================
// Main Demonstration
// ============================================================
int main() {
    list<Quest*> questLog;

    // --------------------------------------------------------
    // TODO: Create several quest objects using new:
    questLog.push_back(new MainQuest(1, "Defeat the Dragon", 500, 9));
    questLog.push_back(new SideQuest(2, "Collect Healing Herbs", 100, 3));
    questLog.push_back(new DailyQuest(3, "Slay 10 Slimes", 50, 5));
    questLog.push_back(new SideQuest(4, "Escort the Merchant", 150, 4));
    questLog.push_back(new MainQuest(5, "Rescue the Prince", 400, 8));

    // TODO: Call printList(questLog, "=== Quest Log ===");
    printList(questLog, "=== Current Quest Log ===");

    // Total potential reward from all quests (matches example)
    int total = 0;
    for (auto it = questLog.begin(); it != questLog.end(); ++it) {
        total += (*it)->calculateReward();
    }
    cout << "Total potential reward from all quests: " << total << " gold\n\n";

    // TODO: Demonstrate findQuestById with an existing id
    //       Use try/catch
    cout << "Searching for quest with id 3...\n";
    try {
        Quest* found = findQuestById(questLog.begin(), questLog.end(), 3);
        cout << "Quest found!\n";
        found->printInfo();
    }
    catch (const QuestNotFoundException& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    cout << "\n";

    // TODO: Demonstrate findQuestById with a missing id
    //       Use try/catch
    cout << "Searching for quest with id 999...\n";
    try {
        Quest* found = findQuestById(questLog.begin(), questLog.end(), 999);
        cout << "Quest found!\n";
        found->printInfo();
    }
    catch (const QuestNotFoundException& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    // --------------------------------------------------------
    // Cleanup
    // --------------------------------------------------------
    for (auto it = questLog.begin(); it != questLog.end(); ++it) {
        delete* it;
    }
    questLog.clear();

    return 0;
}
