#include "BaseGame.hpp"
#include "AdventureGame.hpp"
#include "ClassicGame.hpp"
#include "GameScore.hpp"
#include "IScorable.hpp"
#include "IScorePolicy.hpp"
#include "SpeedBonusPolicy.hpp"
#include "LevelCatalog.hpp"
#include "GameAttempt.hpp"
#include "GameResult.hpp"
#include "PlayerRecords.hpp"
#include "GameSession.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

using namespace minesweeper;

const std::array<GameScore, 3> DIFFICULTY_MULTIPLIERS{
    GameScore{ 1 },   
    GameScore{ 2 },   
    GameScore{ 3 }    
};
GameScore Total(std::span<const GameScore> amounts)
{
    GameScore sum{};
    for (const GameScore amount : amounts)
    {
        sum += amount;
    }
    return sum;
}

int main()
{
    setlocale(LC_ALL, "RUS");
    std::cout << "=== Lab 7: containers, algorithms and lambdas  ===\n";
    std::cout << std::boolalpha;

    std::cout << "\n--- 1. std::array and std::span ---\n";
    std::cout << "Easy multiplier   = " << DIFFICULTY_MULTIPLIERS[0] << "\n";
    std::cout << "Medium multiplier = " << DIFFICULTY_MULTIPLIERS[1] << "\n";
    std::cout << "Hard multiplier   = " << DIFFICULTY_MULTIPLIERS[2] << "\n";
    std::cout << "Sum(multipliers)  = " << Total(DIFFICULTY_MULTIPLIERS) << "\n";
    std::cout << "Sum(first 2)      = " << Total(std::span{ DIFFICULTY_MULTIPLIERS }.first(2)) << "\n";

    const std::vector<GameScore> scores{ GameScore{ 100 }, GameScore{ 200 }, GameScore{ 300 } };
    std::cout << "Sum(scores)       = " << Total(scores) << "\n";
    std::cout << "Sum(first 2 scores) = "<< Total(std::span{ scores }.first(2)) << "\n";

    std::cout << "\n--- 2. vector of unique_ptr<BaseGame> ---\n";
    std::vector<std::unique_ptr<BaseGame>> games;
    games.push_back(std::make_unique<AdventureGame>(std::make_shared<Field>(5, 5, 2), 1, 10));
    games.push_back(std::make_unique<AdventureGame>(std::make_shared<Field>(9, 9, 10), 2, 15));
    games.push_back(std::make_unique<ClassicGame>(std::make_shared<Field>(16, 16, 40), 0));

    std::cout << "games.size() = " << games.size() << "\n";
    std::cout << "Games through BaseGame&:\n";
    std::ranges::for_each(games, [](const auto& game) {
        std::cout << "  " << *game << "\n";
    });

    std::cout << "\n--- 3. list: player attempt history ---\n";
    std::list<GameAttempt> myAttempts;
    myAttempts.push_back({ "Adventure Level 1", 12, GameScore{ 230 }, true });
    myAttempts.push_back({ "Classic 9x9",       45, GameScore{ 180 }, false });
    myAttempts.push_back({ "Adventure Level 2",  8, GameScore{  90 }, false });
    myAttempts.push_back({ "Classic 16x16",     30, GameScore{ 310 }, true });
    myAttempts.push_back({ "Adventure Level 1", 15, GameScore{ 200 }, false });
    std::cout << "Всего попыток: " << myAttempts.size() << "\n";
    auto dup = std::ranges::find_if(myAttempts, [](const GameAttempt& a) {
        return a.gameTitle == "Adventure Level 1" && a.finalScore.GetPoints() == 200;
        });
    if (dup != myAttempts.end()) {
        myAttempts.erase(dup);
        std::cout << "Дубль удалён, осталось: " << myAttempts.size() << "\n";
    }
    myAttempts.sort([](const GameAttempt& a, const GameAttempt& b) {
        return a.finalScore.GetPoints() > b.finalScore.GetPoints();
        });

    std::cout << "Попытки после сортировки:\n";
    for (const auto& a : myAttempts) {
        std::cout << "  " << a.gameTitle << ": " << a.finalScore << "\n";
    }
    std::vector<GameAttempt> completedFromList;  
    std::ranges::copy_if(myAttempts, std::back_inserter(completedFromList),
        [](const GameAttempt& a) { return a.completed; });
    std::cout << "Завершённых (из списка): " << completedFromList.size() << "\n";

    std::cout << "\n--- 4. map: player records (one player) ---\n";
    PlayerRecords myRecords;
    myRecords["Adventure Level 1"] = GameScore{ 230 };
    myRecords["Adventure Level 2"] = GameScore{ 180 };
    myRecords["Classic 9x9"] = GameScore{ 150 };
    myRecords["Adventure Level 1"] += GameScore{ 20 };  

    std::cout << "Adventure Level 1 = " << myRecords["Adventure Level 1"] << "\n";
    std::cout << "Classic 16x16     = " << myRecords["Classic 16x16"] << "\n";
    std::cout << "Has Classic 16x16 = " << myRecords.contains("Classic 16x16") << "\n";

    std::cout << "\nAll records (sorted by game name):\n";
    std::ranges::for_each(myRecords, [](const auto& entry) {
        std::cout << "  " << entry.first << ": " << entry.second << "\n";
    });

  
    std::cout << "\n--- 5. Algorithms ---\n";
    std::vector<GameAttempt> attempts{
        { "Adventure Level 1", 12, GameScore{ 230 }, true  },
        { "Classic 9x9",       45, GameScore{ 180 }, false },
        { "Adventure Level 2",  8, GameScore{  90 }, false },
        { "Classic 16x16",     30, GameScore{ 310 }, true  },
    };

    std::cout << "attempts.size() = " << attempts.size() << "\n";

    std::ranges::sort(attempts, [](const GameAttempt& a, const GameAttempt& b) {
        return a.finalScore.GetPoints() > b.finalScore.GetPoints();
        });

    std::cout << "Sorted by score (desc):\n";
    std::ranges::for_each(attempts, [](const GameAttempt& a) {
        std::cout << "  " << a.gameTitle << ": " << a.finalScore << "\n";
        });

    auto found = std::ranges::find_if(attempts, [](const GameAttempt& a) {
        return a.finalScore.GetPoints() > 200;
        });
    if (found != attempts.end())
    {
        std::cout << "First attempt with score > 200: " << found->gameTitle << "\n";
    }

    auto best = std::ranges::max_element(attempts, {}, &GameAttempt::finalScore);
    std::cout << "Best attempt: " << best->gameTitle << " with " << best->finalScore << "\n";

    std::vector<GameAttempt> completed;
    std::ranges::copy_if(attempts, std::back_inserter(completed),
        [](const GameAttempt& a) { return a.completed; });
    std::cout << "Completed attempts: " << completed.size() << "\n";

    std::cout << "Incomplete game titles: ";
    auto incompleteTitles = attempts
        | std::views::filter([](const GameAttempt& a) { return !a.completed; })
        | std::views::transform([](const GameAttempt& a) { return a.gameTitle; });
    std::ranges::for_each(incompleteTitles, [](const std::string& title) {
        std::cout << title << " ";
        });
    std::cout << "\n";

    const auto removed = std::erase_if(attempts, [](const GameAttempt& a) {
        return a.completed;
        });
    std::cout << "Removed completed: " << removed << "\n";
    std::cout << "attempts.size() after removal = " << attempts.size() << "\n";

    std::cout << "\n--- 6. std::variant: game results ---\n";
    const std::vector<GameResult> results{
        Victory{ 230 },
        Defeat{ 5 },
        Timeout{ 0 },
        Victory{ 180 },
    };

    std::ranges::for_each(results, [](const GameResult& result) {
        std::cout << DescribeResult(result) << "\n";
        });

    std::cout << "Total score = " << TotalScore(results) << "\n";

    GameResult changing = Victory{ 100 };
    std::cout << "Before: " << DescribeResult(changing) << "\n";
    changing = Defeat{ 10 };
    std::cout << "After:  " << DescribeResult(changing) << "\n";

    if (const auto* victory = std::get_if<Victory>(&results[0]))
    {
        std::cout << "get_if finalScore = " << victory->finalScore << "\n";
    }

    std::cout << "\n--- 7. Lambda captures ---\n";
    int threshold = 150;

    const auto byValue = [threshold](const GameAttempt& attempt) {
        return attempt.finalScore.GetPoints() > threshold;
        };
    const auto byReference = [&threshold](const GameAttempt& attempt) {
        return attempt.finalScore.GetPoints() > threshold;
        };

    std::cout << "threshold = " << threshold << "\n";
    std::cout << "by value:     "<< std::count_if(attempts.begin(), attempts.end(),[&byValue](const auto& a) { return byValue(a); }) << "\n";
    std::cout << "by reference: "<< std::count_if(attempts.begin(), attempts.end(),[&byReference](const auto& a) { return byReference(a); }) << "\n";
    threshold = 50;
    std::cout << "threshold changed to " << threshold << "\n";
    std::cout << "by value:     "<< std::count_if(attempts.begin(), attempts.end(),[&byValue](const auto& a) { return byValue(a); }) << "\n";
    std::cout << "by reference: " << std::count_if(attempts.begin(), attempts.end(),[&byReference](const auto& a) { return byReference(a); }) << "\n";

    GameSession session;
    session.AddAttempt({ "Adventure Level 1", 12, GameScore{ 230 }, true });
    session.AddAttempt({ "Classic 9x9",        2, GameScore{ 180 }, false });
    session.AddAttempt({ "Adventure Level 2",  8, GameScore{  90 }, false });

    std::cout << "CountPenalized (grace=" << session.GetGraceMoves() << "): "
        << session.CountPenalized() << "\n";

    int counter = 0;
    auto mutableCopy = [counter]() mutable {
        return ++counter;
    };
    std::cout << "mutable copy call = " << mutableCopy()<< ", outer counter = " << counter << "\n";

    std::cout << "\n--- 8. std::function в поле ---\n";
    std::function<GameScore(int)> scorePolicy = [](int moves) {
        return GameScore{ 10 } *moves;
    };

    std::cout << "linear policy (12 moves):   " << scorePolicy(12) << "\n";

    scorePolicy = [](int moves) {
        return std::min(GameScore{ 5 } *moves, GameScore{ 100 });
    };
    std::cout << "capped policy (12 moves):   " << scorePolicy(12) << "\n";
    std::cout << "capped policy (40 moves):   " << scorePolicy(40) << "\n";

    const SpeedBonusPolicy speedPolicy;
    std::cout << "SpeedBonusPolicy(5 cells, 120 sec): "<< speedPolicy.Calculate(5, 120) << " очков\n";

    std::cout << "\n--- 9. Generic lambda ---\n";
    auto printAll = [](const auto& container) {
        std::ranges::for_each(container, [](const auto& element) {
            std::cout << element << "; ";
        });
        std::cout << "\n";
    };

    printAll(DIFFICULTY_MULTIPLIERS);
    printAll(myAttempts);
    printAll(scores);
    printAll(myRecords | std::views::keys);

    return 0;
}