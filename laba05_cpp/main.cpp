#include "BaseGame.hpp"
#include "AdventureGame.hpp"
#include "ClassicGame.hpp"
#include "IScorable.hpp"
#include "IScorePolicy.hpp"
#include "SpeedBonusPolicy.hpp"
#include "ComboPolicy.hpp"
#include "Exceptions.hpp"
#include <iostream>
#include <vector>
#include <memory>
namespace minesweeper
{
    void AwardBonus(IScorable& game, int bonus) {
        std::cout << "  [Система] Начисляем бонус " << bonus << "...\n";
        game.AddScore(bonus);
        std::cout << "  [Система] Текущий счёт: " << game.GetScore() << "\n";
    }
}

using namespace minesweeper;
int main() {
    setlocale(LC_ALL, "RUS");
    std::cout << "=== ЛР №5: Полиморфизм, Стратегии и Исключения (Сапёр) ===\n\n";
    std::vector<std::unique_ptr<BaseGame>> games;
    games.push_back(std::make_unique<ClassicGame>(std::make_shared<Field>(9, 9, 10), 0));
    auto adventure = std::make_unique<AdventureGame>(std::make_shared<Field>(5, 5, 2), 1, 10);
    adventure->SetScorePolicy(std::make_unique<SpeedBonusPolicy>());
    games.push_back(std::move(adventure));

    for (const auto& g : games) {
        std::cout << "\n--- Анализ игры ---\n";
        std::cout << "Тип игры (раннее связывание): " << g->GetKind() << "\n";
        std::cout << "Описание (позднее связывание): " << g->Describe() << "\n";

        if (auto* scorable = dynamic_cast<IScorable*>(g.get())) {
            std::cout << "  -> Игра поддерживает систему очков.\n";

            try {
                AwardBonus(*scorable, 50);
                if (auto* adv = dynamic_cast<AdventureGame*>(g.get())) {
                    adv->FinishGame(120);
                }
                std::cout << "  [Стратегия] Завершаем игру ...\n";
                std::cout << "  [Провокация] Пытаемся начислить -100 очков...\n";
                AwardBonus(*scorable, -100);

            }
            catch (const NegativeScoreException& e) {
                std::cerr << "  [ПЕРЕХВАЧЕНО ИСКЛЮЧЕНИЕ] " << e.what() << "\n";
            }
            catch (const std::exception& e) {
                std::cerr << "  [НЕИЗВЕСТНАЯ ОШИБКА] " << e.what() << "\n";
            }
        }
        else {
            std::cout << "  -> Эта игра не умеет начислять очки (нет интерфейса IScorable).\n";
        }
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}