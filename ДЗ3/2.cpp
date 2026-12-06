// concept Streamable - сработает, только если оперделен вывод  (f(vector) - ломает)
// concept Comparable - сработает, только если два объекта можно сравнить через == (f(int, vector) - ломает)
// std::same_as<Key, First> сработает только если одного типа (f(int, string) - ломает)
// доп. команда 
// Команда delete room/course i

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <concepts>
#include <ostream>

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
    RangeError() : BaseError("index out of range") {}
};

class NotFoundError : public BaseError {
public:
    NotFoundError() : BaseError("not found") {}
};

template <typename T>
concept Streamable = requires(std::ostream& os, const T& value) {
    { os << value } -> std::convertible_to<std::ostream&>;
};

template <typename T>
concept Comparable = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
};

template <typename First, typename Second>
    requires Streamable<First> && Streamable<Second>
class Pair {
protected:
    First first;
    Second second;
public:
    Pair(First first, Second second) : first(first), second(second) {}

    First  getFirst() const { return first; }
    Second getSecond() const { return second; }

    bool operator==(const Pair& other) const
        requires Comparable<First> && Comparable<Second> {
        return first == other.first && second == other.second;
    }

    friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
        os << "(" << pair.first << ", " << pair.second << ")";
        return os;
    }
};

template <typename First, typename Second>
    requires Streamable<First> && Streamable<Second>
void print_journal(const std::vector<Pair<First, Second>>& journal) {
    if (journal.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < journal.size(); ++i) {
        std::cout << journal[i] << " ";
    }
    std::cout << "\n";
}

template <typename First, typename Second, typename Key>
    requires Streamable<First> && Streamable<Second>
          && Comparable<First>
          && std::same_as<Key, First>
void find_in_journal(const std::vector<Pair<First, Second>>& journal, const Key& key) {
    for (const Pair<First, Second>& pair : journal) {
        if (pair.getFirst() == key) {
            std::cout << pair << "\n";
            return;
        }
    }
    throw NotFoundError();
}

template <typename First, typename Second>
    requires Streamable<First> && Streamable<Second>
          && Comparable<First> && Comparable<Second>
void eq_in_journal(const std::vector<Pair<First, Second>>& journal,
                   int i, int j) {
    if (i < 0 || j < 0 ||
        i >= static_cast<int>(journal.size()) ||
        j >= static_cast<int>(journal.size())) {
        throw RangeError();
    }
    std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << "\n";
}


template <typename First, typename Second>
void delete_in_journal(std::vector<Pair<First, Second>>& journal, int i) {
    if (i < 0 || i >= static_cast<int>(journal.size())) {
        throw RangeError();
    }
    journal.erase(journal.begin() + i);
}

void read_command(const std::string& command,
                  std::vector<Pair<std::string, int>>& room,
                  std::vector<Pair<int, std::string>>& course) {
    std::istringstream ss(command);
    std::string cmd;
    std::string tail;
    if (!(ss >> cmd)) {
        throw ParseError();
    }

    if (cmd == "put") {
        std::string journal;
        if (!(ss >> journal)) {
            throw ParseError();
        }
        if (journal == "room") {
            std::string name;
            int aud;
            if (!(ss >> name >> aud)) {
                throw ParseError();
            }
            if (ss >> tail) {
                throw ParseError();
            }
            room.emplace_back(name, aud);
        } else if (journal == "course") {
            int slot;
            std::string title;
            if (!(ss >> slot >> title)) {
                throw ParseError();
            }
            if (ss >> tail) {
                throw ParseError();
            }
            course.emplace_back(slot, title);
        } else {
            throw ParseError();
        }
    } else if (cmd == "print") {
        std::string journal;
        if (!(ss >> journal)) {
            throw ParseError();
        }
        if (journal == "room") {
            print_journal(room);
        } else if (journal == "course") {
            print_journal(course);
        } else {
            throw ParseError();
        }
    } else if (cmd == "find") {
        std::string journal;
        if (!(ss >> journal)) {
            throw ParseError();
        }
        if (journal == "room") {
            std::string name;
            if (!(ss >> name)) {
                throw ParseError();
            }
            if (ss >> tail) {
                throw ParseError();
            }
            find_in_journal(room, name);
        } else if (journal == "course") {
            int slot;
            if (!(ss >> slot)) {
                throw ParseError();
            }
            if (ss >> tail) {
                throw ParseError();
            }
            find_in_journal(course, slot);
        } else {
            throw ParseError();
        }
    } else if (cmd == "eq") {
        std::string journal;
        if (!(ss >> journal)) {
            throw ParseError();
        }
        int i, j;
        if (!(ss >> i >> j)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (journal == "room") {
            eq_in_journal(room, i, j);
        } else if (journal == "course") {
            eq_in_journal(course, i, j);
        } else {
            throw ParseError();
        }
    } else if (cmd == "delete") {
        std::string journal;
        if (!(ss >> journal)) {
            throw ParseError();
        }
        int i;
        if (!(ss >> i)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (journal == "room") {
            delete_in_journal(room, i);
        } else if (journal == "course") {
            delete_in_journal(course, i);
        } else {
            throw ParseError();
        }
    } else {
        throw ParseError();
    }
}

int main() {
    std::vector<Pair<std::string, int>> room;
    std::vector<Pair<int, std::string>> course;
    std::string command;
    while (std::getline(std::cin, command)) {
        if (command == "quit") break;
        try {
            read_command(command, room, course);
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}