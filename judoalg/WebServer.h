#pragma once
// winsock2.h треба підключати раніше за windows.h
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Athlete.h"
#include "Competition.h"
#include "ILogger.h"
#include "Opponent.h"
#include "RandomGenerator.h"
#include "Referee.h"
#include "Secondant.h"
#include "Tatami.h"

// Простий веб-сервер на сокетах.
// Браузер відкриває http://localhost:8080 і отримує сторінку index.html.
// JavaScript на сторінці надсилає запит /fight?name=...&belt=...
// Сервер проводить поєдинок і повертає результат текстом.
class WebServer {
public:
    WebServer(int port, ILogger* logger = nullptr)
        : port(port), logger(logger) {
    }

    void run() {
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);

        SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);  // тільки з цього комп'ютера
        address.sin_port = htons(static_cast<u_short>(port));

        if (bind(serverSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
            std::cout << "Не вдалося запустити сервер на порту " << port << "." << std::endl;
            if (logger) logger->error("Не вдалося запустити веб-сервер на порту " + std::to_string(port) + ".");
            closesocket(serverSocket);
            WSACleanup();
            return;
        }
        listen(serverSocket, SOMAXCONN);

        std::cout << std::endl << "=== ВЕБ-СЕРВЕР ===" << std::endl;
        std::cout << "Відкрийте в браузері: http://localhost:" << port << std::endl;
        std::cout << "Щоб зупинити сервер, закрийте це вікно." << std::endl;
        if (logger) logger->info("Веб-сервер запущено на порту " + std::to_string(port) + ".");

        while (true) {
            SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
            if (clientSocket == INVALID_SOCKET) {
                continue;
            }

            // Якщо браузер нічого не надіслав за 2 секунди, не чекаємо далі
            DWORD timeout = 2000;
            setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
                       reinterpret_cast<const char*>(&timeout), sizeof(timeout));

            char buffer[4096];
            int received = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (received > 0) {
                buffer[received] = '\0';
                std::string response = handleRequest(buffer);
                send(clientSocket, response.c_str(), static_cast<int>(response.size()), 0);
            }
            closesocket(clientSocket);
        }
    }

private:
    int port;
    ILogger* logger;

    // Перший рядок запиту виглядає так: GET /fight?name=Андрій&belt=Білий HTTP/1.1
    std::string handleRequest(const std::string& request) {
        std::string method;
        std::string path;
        std::istringstream firstLine(request);
        firstLine >> method >> path;

        if (path == "/") {
            return sendPage();
        }
        if (path.rfind("/fight?", 0) == 0) {
            std::string query = path.substr(7);  // усе після "/fight?"
            return makeResponse("200 OK", "text/plain; charset=utf-8", handleFight(query));
        }
        return makeResponse("404 Not Found", "text/plain; charset=utf-8", "Сторінку не знайдено");
    }

    std::string sendPage() {
        std::ifstream file("index.html");
        if (!file) {
            return makeResponse("404 Not Found", "text/plain; charset=utf-8",
                                "Файл index.html не знайдено поруч із програмою");
        }
        std::stringstream content;
        content << file.rdbuf();
        return makeResponse("200 OK", "text/html; charset=utf-8", content.str());
    }

    // Тут наша логіка: проводимо поєдинок і повертаємо результат
    std::string handleFight(const std::string& query) {
        std::string name = getParameter(query, "name");
        std::string belt = getParameter(query, "belt");

        if (name.empty()) {
            return "Помилка: введіть ім'я спортсмена.";
        }
        if (logger) logger->info("Веб-запит: поєдинок для " + name + " (" + belt + " пояс).");

        RandomGenerator randomGenerator;
        Competition competition("Веб-поєдинок", "Онлайн", Opponent("Максим", 18, 63.5, "Синій"),
                                Referee("Олег", 12), Secondant("Роман"), Tatami(), randomGenerator);
        competition.setLogger(logger);

        Athlete athlete(name, 18, 60.0, belt);
        bool athleteWon = competition.fight(athlete);

        std::string result = athleteWon ? "Переміг " + name + "!" : "Переміг суперник Максим.";
        result += " Рахунок " + std::to_string(athlete.getScore()) + " : "
                + std::to_string(competition.opponent.getScore()) + ".";
        return result;
    }

    // Шукає значення параметра в рядку name=...&belt=...
    std::string getParameter(const std::string& query, const std::string& key) {
        size_t start = query.find(key + "=");
        if (start == std::string::npos) {
            return "";
        }
        start += key.size() + 1;
        size_t end = query.find('&', start);
        if (end == std::string::npos) {
            end = query.size();
        }
        return urlDecode(query.substr(start, end - start));
    }

    // Браузер кодує українські літери як %D0%90..., тут перетворюємо їх назад
    std::string urlDecode(const std::string& text) {
        std::string result;
        for (size_t i = 0; i < text.size(); i++) {
            if (text[i] == '%' && i + 2 < text.size()) {
                std::string hex = text.substr(i + 1, 2);
                result += static_cast<char>(std::strtol(hex.c_str(), nullptr, 16));
                i += 2;
            }
            else if (text[i] == '+') {
                result += ' ';
            }
            else {
                result += text[i];
            }
        }
        return result;
    }

    std::string makeResponse(const std::string& status, const std::string& contentType, const std::string& body) {
        return "HTTP/1.1 " + status + "\r\n"
               "Content-Type: " + contentType + "\r\n"
               "Content-Length: " + std::to_string(body.size()) + "\r\n"
               "Connection: close\r\n"
               "\r\n" + body;
    }
};
