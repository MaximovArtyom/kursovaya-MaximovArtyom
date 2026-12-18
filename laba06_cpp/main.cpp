#include "BaseGame.hpp"
#include "AdventureGame.hpp"
#include "ClassicGame.hpp"
#include "GameScore.hpp"        
#include "LevelCatalog.hpp"     
#include "GameStatistics.hpp"
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

using namespace minesweeper;

int main()
{
    setlocale(LC_ALL, "RUS");
    std::cout << "=== Lab 6: static polymorphism (Minesweeper) ===\n\n";
    std::cout << "--- 1. GameScore: operators ---\n";
    GameScore bonus{ 100 };
    GameScore deposit{ 50 };

    GameScore total = deposit + bonus;
    total += GameScore{ 150 };

    std::cout << "bonus = " << bonus << "\n";
    std::cout << "deposit = " << deposit << "\n";
    std::cout << "total = deposit + bonus = " << total << "\n";

    std::cout << std::boolalpha;
    std::cout << "deposit < bonus: " << (deposit < bonus) << "\n";
    std::cout << "bonus == GameScore{100}: " << (bonus == GameScore{ 100 }) << "\n";
    std::cout << std::noboolalpha;

    std::cout << "bonus * 3 = " << (bonus * 3) << "\n";
    std::cout << "3 * bonus = " << (3 * bonus) << "\n\n";

    std::cout << "--- 2. LevelCatalog: class template + Find overloads ---\n";
    LevelCatalog<AdventureGame> adventureLevels{ "Adventure" };
    adventureLevels.Add(std::make_unique<AdventureGame>(
        std::make_shared<Field>(5, 5, 2), 1, 10));

    LevelCatalog<ClassicGame> classicLevels{ "Classic" };
    auto classic = std::make_unique<ClassicGame>(
        std::make_shared<Field>(9, 9, 10), 0);
    classicLevels.Add(std::move(classic));

    std::cout << "adventureLevels.Size() = " << adventureLevels.Size() << "\n";
    std::cout << "classicLevels.Size() = " << classicLevels.Size() << "\n";
    std::cout << "adventureLevels.CountAvailable() = "
        << adventureLevels.CountAvailable() << "\n";

    if (auto* byTitle = adventureLevels.Find("Adventure"))
    {
        std::cout << "Find by title: " << byTitle->Describe() << "\n";
    }

    const int level1Number = adventureLevels[0].GetGameNumber();
    if (auto* byNumber = adventureLevels.Find(level1Number))
    {
        std::cout << "Find by number " << level1Number << ": "
            << byNumber->Describe() << "\n";
    }
    std::cout << "\n";

    std::cout << "--- 3. TakeAll + friend operator<< (BaseGame&) ---\n";
    LevelCatalog<BaseGame> allGames{ "All games" };
    allGames.TakeAll(adventureLevels);
    allGames.TakeAll(classicLevels);

    std::cout << "allGames.Size() = " << allGames.Size() << "\n";
    std::cout << "adventureLevels.Size() = " << adventureLevels.Size() << "\n";
    std::cout << "classicLevels.Size() = " << classicLevels.Size() << "\n";
    std::cout << "allGames.CountAvailable() = "
        << allGames.CountAvailable() << "\n";

  
    for (std::size_t i = 0; i < allGames.Size(); ++i)
    {
        std::cout << "allGames[" << i << "] = " << allGames[i] << "\n";
    }

    if (auto* found = allGames.Find("Adventure"))
    {
        std::cout << "Find Adventure: " << found->Describe() << "\n";
    }
    std::cout << "\n";

   
    std::cout << "--- 4. Percent: function template + concept ---\n";
    const std::size_t totalGames = allGames.Size();
    const std::size_t completedGames = allGames.CountCompleted();

    std::cout << "Percent(completedGames, totalGames) = "
        << GameStatistics::Percent(completedGames, totalGames) << "%\n";
    std::cout << "Percent(1.5, 6.0) = "
        << GameStatistics::Percent(1.5, 6.0) << "%\n";

    std::cout << "adventureLevels.PercentCompleted(2, 8) = "
        << adventureLevels.PercentCompleted(2, 8) << "%\n";

    // Вызов с недопустимым типом (не скомпилируется благодаря концепту Numeric):
    // GameStatistics::Percent(std::string{"3"}, std::string{"12"});

    return 0;
}