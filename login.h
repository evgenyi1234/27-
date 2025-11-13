#pragma once
#include <fstream>
#include <string>
#include <shared_mutex>
#include <iostream>
#include <vector>


static int counterLogString = 0;
class Logg {
public:
    Logg(const std::string& filename) : file(filename) {}

    ~Logg() {
        file.close();
    }

    //std::fstream& 
    void writeLog(std::ostream& outputStream, std::fstream& file) {
        std::unique_lock (mutex);
        if (!file)
            std::cout << "file not open!";
        std::streambuf* oldCoutStreamBuf = outputStream.rdbuf(); // Ñîõðàíåíèå òåêóùåãî áóôåðà âûâîäà
        file << ++counterLogString << ". " << oldCoutStreamBuf << std::endl;
    }

    void writeLog(const char* outputStr, std::fstream& file) {
        std::unique_lock (mutex);
        if (!file) {
            std::cout << "file not open!";
            return;
        }
        std::streambuf* oldCoutStreamBuf = std::cout.rdbuf(); // Ïîëó÷åíèå òåêóùåãî áóôåðà âûâîäà

        file << ++counterLogString << ". " << "Message received: " << outputStr << std::endl;
    }

    void LogString() {
        std::unique_lock (mutex);
        file.close();
        file.open("log.txt", std::ios::in);
        file.seekg(0);
        if (!file) { // Ïðîâåðêà íà óñïåøíîå îòêðûòèå ôàéëà
            std::cout << "Error opening file." << std::endl;
        }

        std::vector<std::string> lines; // Âåêòîð äëÿ õðàíåíèÿ ñòðîê

        std::string line{ 0 };
        while (std::getline(file, line)) { // Ñ÷èòûâàåì ñòðîêè èç ôàéëà
            lines.push_back(line);
        }

        if (lines.empty()) { // Ïðîâåðêà íàëè÷èÿ ñòðîê â ôàéëå
            //std::cout << "File is empty." << std::endl;
            return;
        }

        std::string lastLine = lines.back(); // Ïîëó÷àåì ïîñëåäíþþ ñòðîêó

        size_t dotPosition = lastLine.find_first_of('.'); // Íàõîäèì ïîçèöèþ ïîñëåäíåé òî÷êè

        if (dotPosition == std::string::npos) { // Ïðîâåðêà íàëè÷èÿ òî÷êè â ñòðîêå
            std::cout << "Dot not found in the last line." << std::endl;
        }

        std::string charactersBeforeDot = lastLine.substr(0, dotPosition); // Ïîëó÷àåì ñèìâîëû äî òî÷êè
        counterLogString = std::stoi(charactersBeforeDot);
        // std::cout << charactersBeforeDot << std::endl;

    }

    std::string readLog() {
        std::shared_lock<std::shared_mutex> lock(mutex);
        std::string logContent;
        std::string line;
        file.clear(); // Î÷èùàåì îøèáêè ïîòîêà
        file.seekg(0); // Ïåðåìåùàåì óêàçàòåëü ÷òåíèÿ â íà÷àëî ôàéëà
        while (std::getline(file, line)) { // Ñ÷èòûâàåì ñòðîêè èç ôàéëà
            logContent += line + "\n"; // Äîáàâëÿåì ñ÷èòàííóþ ñòðîêó â êîíòåíò ëîãà
        }
        return logContent;
    }

private:
    std::fstream file;
    std::shared_mutex mutex;
};