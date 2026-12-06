// copy-and-swap в operator=(const Draft&)
// move-and-swap в operator=(const Draft&&)
// move a a оставляет прежним

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <cstring>

class BaseError : public std::runtime_error {
public:
    BaseError(const std::string& msg) : std::runtime_error(msg) {}
};

class ParseError : public BaseError {
public:
    ParseError() : BaseError("unknown command") {}
};

class NotFoundError : public BaseError {
public:
    NotFoundError() : BaseError("draft not found") {}
};

class Draft {
protected:
    char* data;
    std::size_t size;
    std::size_t capacity;
    
    public:
    Draft() : data(nullptr), size(0), capacity(0) {}
    
    ~Draft() {
        delete[] data;
    }
    
    void swap(Draft& other) {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

    // конструктор копирования
    Draft(const Draft& other) 
        : data(nullptr), size(other.size), capacity(other.capacity) {
        if (capacity > 0) {
            data = new char[capacity];
            std::copy(other.data, other.data + size, data);
        }
    }

    // конструктор перемещения
    Draft(Draft&& other) 
        : data(other.data), size(other.size), capacity(other.capacity) {
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    // копирующее присваивание (copy-and-swap)
    Draft& operator=(const Draft& other) {
        if (this != &other) {
            Draft temp(other);
            swap(temp);
        }
        return *this;
    }

    // перемещающее присваивание (move-and-swap)
    Draft& operator=(Draft&& other) {
        if (this != &other) {
            Draft temp(std::move(other));
            swap(temp);
        }
        return *this;
    }


    void append(const std::string& s) {
        if (s.empty()) return;
        std::size_t new_size = size + s.size();
        if (new_size > capacity) {
            std::size_t new_cap = std::max(capacity * 2, new_size);
            char* new_data = new char[new_cap];
            if (data) {
                std::copy(data, data + size, new_data);
            }
            delete[] data;
            data = new_data;
            capacity = new_cap;
        }
        std::copy(s.begin(), s.end(), data + size);
        size = new_size;
    }

    void clear() {
        size = 0;
    }

    friend std::ostream& operator<<(std::ostream& os, const Draft& draft) {
        if (draft.size == 0) {
            os << "(empty)";
        } else {
            os.write(draft.data, draft.size);
        }
        return os;
    }
};

void read_command(const std::string& command, 
                  std::unordered_map<std::string, Draft>& drafts) {
    std::istringstream ss(command);
    std::string cmd;
    std::string tail;
    if (!(ss >> cmd)) {
        throw ParseError();
    }

    if (cmd == "new") {
        std::string name;
        if (!(ss >> name)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        drafts.insert_or_assign(name, Draft());
    } else if (cmd == "append") {
        std::string name, text;
        if (!(ss >> name >> text)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (drafts.find(name) == drafts.end()) {
            throw NotFoundError();
        }
        drafts[name].append(text);
    } else if (cmd == "copy") {
        std::string dst, src;
        if (!(ss >> dst >> src)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (drafts.find(dst) == drafts.end() || drafts.find(src) == drafts.end()) {
            throw NotFoundError();
        }
        drafts[dst] = drafts[src];
    } else if (cmd == "move") {
        std::string dst, src;
        if (!(ss >> dst >> src)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (drafts.find(dst) == drafts.end() || drafts.find(src) == drafts.end()) {
            throw NotFoundError();
        }
        drafts[dst] = std::move(drafts[src]);
    } else if (cmd == "show") {
        std::string name;
        if (!(ss >> name)) {
            throw ParseError();
        }
        if (ss >> tail) {
            throw ParseError();
        }
        if (drafts.find(name) == drafts.end()) {
            throw NotFoundError();
        }
        std::cout << drafts[name] << "\n";
    } else {
        throw ParseError();
    }
}

int main() {
    std::unordered_map<std::string, Draft> drafts;
    std::string command;
    
    while (std::getline(std::cin, command)) {
        if (command == "quit") break;
        try {
            read_command(command, drafts);
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}