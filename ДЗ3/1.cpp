// доп. команда: average - выводит среднее
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>


class BaseError : public std::runtime_error {
public:
    BaseError(const std::string& msg) : std::runtime_error(msg) {}
};

class ParseError : public BaseError {
public:
    ParseError() : BaseError("unknown command") {}
};

class RangeError : public BaseError {
public:
    RangeError() : BaseError("score out of range") {}
};

class StateError : public BaseError {
public:
    StateError() : BaseError("journal is empty") {}
};

class LabWork {
protected:
    int id;
    int score;
public:
    LabWork(int id, int score) : id(id), score(score) {}
    int getId()    const { return id; }
    int getScore() const { return score; }
};

class Journal {
protected:
    std::vector<LabWork> works;
    long long total = 0;
public:
    void add(int id, int score) {
        if (score < 0 || score > 10) {
            throw RangeError();
        }
        works.emplace_back(id, score);
        total += score;
    }

    void undo() {
        if (works.empty()) {
            throw StateError();
        }
        total -= works.back().getScore();
        works.pop_back();
    }

    void list() const {
        if (works.empty()) {
            std::cout << "(empty)\n";
            return;
        }
        for (std::size_t i = 0; i < works.size(); ++i) {
            if (i) std::cout << " ";
            std::cout << works[i].getId() << ":" << works[i].getScore();
        }
        std::cout << "\n";
    }

    void avg() const {
        if (works.empty()) {
            throw StateError();
        }
        std::cout << "average: " << static_cast<double>(total) / works.size() << "\n";
    }
};

void read_command(const std::string& command, Journal& journal) {
    std::istringstream ss(command);
    std::string cmd;
    std::string tail;
    if (!(ss >> cmd)) throw ParseError();

    if (cmd == "undo") {
        if (ss >> tail) throw ParseError();
        journal.undo();
    } else if (cmd == "list") {
        if (ss >> tail) throw ParseError();
        journal.list();
    } else if (cmd == "average") {
        if (ss >> tail) throw ParseError();
        journal.avg();
    } else if (cmd == "add") {
        int id, score;
        if (!(ss >> id >> score)) throw ParseError();
        if (ss >> tail) throw ParseError();
        journal.add(id, score);
    } else {
        throw ParseError();
    }
}

int main() {
    Journal journal;
    std::string command;
    while (std::getline(std::cin, command)) {
        if (command == "stop") break;
        try {
            read_command(command, journal);
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}