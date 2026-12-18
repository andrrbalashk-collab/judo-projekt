#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "IFighter.h"
#include "ILogger.h"
#include "IPrintable.h"
#include "IRandomGenerator.h"
#include "JudoRules.h"
#include "Opponent.h"
#include "Referee.h"
#include "Secondant.h"
#include "Tatami.h"

class Competition : public IPrintable {
public:
    std::string name;
    std::string location;
    std::vector<IFighter*> participants;
    Opponent opponent;
    Referee referee;
    Secondant secondant;
    Tatami tatami;
    ILogger* logger = nullptr;

    Competition(const std::string& name, const std::string& location, const Opponent& opponent,
                const Referee& referee, const Secondant& secondant, const Tatami& tatami,
                IRandomGenerator& randomGenerator)
        : name(name), location(location), opponent(opponent),
          referee(referee), secondant(secondant), tatami(tatami),
          randomGenerator(randomGenerator) {
    }

    // Поки логер не задано (nullptr), змагання нічого не записують
    void setLogger(ILogger* newLogger) {
        logger = newLogger;
    }

    void addParticipant(IFighter& fighter) {
        participants.push_back(&fighter);
        std::cout << fighter.getName() << " доданий до змагань." << std::endl;
        if (logger) logger->info(fighter.getName() + " доданий до змагань \"" + name + "\".");
    }

    void startFights() {
        if (participants.empty()) {
            std::cout << "Немає учасників для бою!" << std::endl;
            if (logger) logger->error("Немає учасників для бою!");
            return;
        }

        int wins = 0;
        for (IFighter* athlete : participants) {
            if (fight(*athlete)) {
                wins++;
            }
        }

        std::cout << std::endl << "=== ПІДСУМОК ЗМАГАНЬ ===" << std::endl;
        std::cout << "Наш клуб виграв " << wins << " з " << participants.size() << " поєдинків." << std::endl;
        for (IFighter* athlete : participants) {
            std::cout << athlete->getName() << ": " << athlete->getScore() << " балів" << std::endl;
        }
        std::cout << opponent.getName() << " (суперник): " << opponent.getScore() << " балів" << std::endl;

        if (logger) logger->info("Підсумок: наш клуб виграв " + std::to_string(wins) + " з "
                                 + std::to_string(participants.size()) + " поєдинків.");
    }

    bool fight(IFighter& athlete) {
        std::cout << std::endl << "=== ПОЧАТОК ПОЄДИНКУ ===" << std::endl;
        referee.judgeFight();
        secondant.supportAthlete(athlete.getName());

        std::cout << std::endl << "Сутичка: " << athlete.getName() << " (" << athlete.getBelt() << " пояс) проти "
                  << opponent.getName() << " (" << opponent.getBelt() << " пояс)" << std::endl;
        if (logger) logger->info("Початок поєдинку: " + athlete.getName() + " проти " + opponent.getName() + ".");

        int athletePoints = 0;
        int opponentPoints = 0;
        bool finishedEarly = false;

        for (int attack = 1; attack <= ATTACKS_PER_FIGHT && !finishedEarly; attack++) {
            std::cout << "Атака " << attack << ": ";
            finishedEarly = doAttack(athlete, athletePoints, opponentPoints);
        }

        if (athletePoints == opponentPoints) {
            std::cout << "Нічия в основний час. ЗОЛОТА ОЦІНКА!" << std::endl;
            if (logger) logger->info("Нічия в основний час, золота оцінка.");
            while (athletePoints == opponentPoints) {
                std::cout << "Золота оцінка: ";
                doAttack(athlete, athletePoints, opponentPoints);
            }
        }

        athlete.addPoints(athletePoints);
        opponent.addPoints(opponentPoints);

        std::cout << "Рахунок: " << athlete.getName() << " " << athletePoints << " : "
                  << opponentPoints << " " << opponent.getName() << std::endl;

        std::cout << std::endl << "=== ЗАВЕРШЕННЯ ПОЄДИНКУ ===" << std::endl;

        bool athleteWon = athletePoints > opponentPoints;
        std::string winnerName = athleteWon ? athlete.getName() : opponent.getName();
        std::cout << "ПЕРЕМОЖЕЦЬ: " << winnerName << "!" << std::endl;
        if (logger) logger->info("Переможець: " + winnerName + ", рахунок " + std::to_string(athletePoints)
                                 + " : " + std::to_string(opponentPoints) + ".");
        return athleteWon;
    }

    void showInfo() override {
        std::cout << std::endl << "=== ЗМАГАННЯ ===" << std::endl;
        std::cout << "Назва: " << name << std::endl;
        std::cout << "Місце проведення: " << location << std::endl;

        showSection("Інформація про Татамі", tatami);
        showSection("Інформація про Рефері", referee);
        showSection("Інформація про Секунданта", secondant);
        showSection("Інформація про Суперника", opponent);

        std::cout << std::endl << "--- Учасники ---" << std::endl;
        for (size_t i = 0; i < participants.size(); i++) {
            std::cout << i + 1 << ". " << participants[i]->getName() << std::endl;
        }
    }

private:
    IRandomGenerator& randomGenerator;

    bool doAttack(IFighter& athlete, int& athletePoints, int& opponentPoints) {
        int athleteSkill = athlete.getSkill();
        int opponentSkill = opponent.getSkill();

        bool athleteAttacks = randomGenerator.next(1, athleteSkill + opponentSkill) <= athleteSkill;

        std::string attackerName = athleteAttacks ? athlete.getName() : opponent.getName();
        int& attackerPoints = athleteAttacks ? athletePoints : opponentPoints;

        int roll = randomGenerator.next(1, 10);
        if (roll <= 5) {
            std::cout << attackerName << " атакує, але кидок не вдався." << std::endl;
            return false;
        }
        if (roll <= 8) {
            attackerPoints += WAZA_ARI_POINTS;
            std::cout << attackerName << " виконує кидок: ВАЗА-АРІ (+" << WAZA_ARI_POINTS << ")" << std::endl;
            if (logger) logger->info(attackerName + ": ваза-арі (+" + std::to_string(WAZA_ARI_POINTS) + ").");
            if (attackerPoints >= 2 * WAZA_ARI_POINTS) {
                std::cout << "Два ваза-арі дорівнюють іппону! Поєдинок закінчено достроково." << std::endl;
                return true;
            }
            return false;
        }
        attackerPoints += IPPON_POINTS;
        std::cout << attackerName << " виконує чистий кидок: ІППОН! (+" << IPPON_POINTS << ")" << std::endl;
        if (logger) logger->info(attackerName + ": іппон (+" + std::to_string(IPPON_POINTS) + ").");
        return true;
    }

    void showSection(const std::string& title, IPrintable& item) {
        std::cout << std::endl << "--- " << title << " ---" << std::endl;
        item.showInfo();
    }
};
