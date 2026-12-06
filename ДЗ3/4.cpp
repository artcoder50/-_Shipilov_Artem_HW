// доп. команда: 
// filter_course_older c — оставляет, если course > c
// filter_course_younger c — оставляет, если course < c

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class BaseError : public std::runtime_error {
 public:
  BaseError(const std::string& msg) : std::runtime_error(msg) {}
};

class ParseError : public BaseError {
 public:
  ParseError() : BaseError("unknown command") {}
};

class Request {
 private:
  int id;
  int course;
  int priority;

 public:
  Request(int id, int course, int priority)
      : id(id), course(course), priority(priority) {}

  int getId() const { return id; }
  int getCourse() const { return course; }
  int getPriority() const { return priority; }

  friend std::ostream& operator<<(std::ostream& os, const Request& req) {
    os << req.id << ":" << req.course << ":" << req.priority;
    return os;
  }
};

// класс - функтор
class IsCourse {
 private:
  int target;

 public:
  IsCourse(int target) : target(target) {}
  bool operator()(const Request& req) const {
    return req.getCourse() == target;
  }
};

// лямбда № 1 с захватом
void filter_requests(std::vector<Request>& requests, std::function<bool(const Request&)> predicat) {
  std::erase_if(requests, [&predicat](const Request& r) { 
    return !predicat(r); 
  });
}

void print_requests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  std::for_each(requests.begin(), requests.end(), // лямбда № 2
                [](const Request& req) { std::cout << req << " "; });
  std::cout << "\n";
}

// лямбда № 3
void sort_by_priority(std::vector<Request>& requests) {
  std::sort(requests.begin(), requests.end(),
            [](const Request& a, const Request& b) {
              return a.getPriority() > b.getPriority();
        });
}

void read_command(const std::string& command, std::vector<Request>& requests) {
  std::istringstream ss(command);
  std::string cmd;
  std::string tail;
  if (!(ss >> cmd)) {
    throw ParseError();
  }

  if (cmd == "add") {
    int id, course, priority;
    if (!(ss >> id >> course >> priority)) {
      throw ParseError();
    }
    if (ss >> tail) {
      throw ParseError();
    }
    requests.push_back(Request(id, course, priority));
  } else if (cmd == "print") {
    if (ss >> tail) {
      throw ParseError();
    }
    print_requests(requests);
  } else if (cmd == "filter_course") {
    int c;
    if (!(ss >> c)) {
      throw ParseError();
    }
    if (ss >> tail) {
      throw ParseError();
    }
    filter_requests(requests, IsCourse(c)); // класс-функтор
  } else if (cmd == "filter_course_older") {
    int c;
    if (!(ss >> c)) {
      throw ParseError();
    }
    if (ss >> tail) {
      throw ParseError();
    }
    filter_requests(requests, [c](const Request& r) {
      return std::greater<int>()(r.getCourse(), c);  // std::function
    });
  } else if (cmd == "filter_course_younger") {
    int c;
    if (!(ss >> c)) {
      throw ParseError();
    }
    if (ss >> tail) {
      throw ParseError();
    }
    filter_requests(requests, [c](const Request& r) {  // std::function
      return std::less<int>()(r.getCourse(), c);
    });
  } else if (cmd == "sort_priority") {
    if (ss >> tail) {
      throw ParseError();
    }
    sort_by_priority(requests);
  } else {
    throw ParseError();
  }
}

int main() {
  std::vector<Request> requests;
  std::string command;

  while (std::getline(std::cin, command)) {
    if (command == "quit") break;
    try {
      read_command(command, requests);
    } catch (const std::exception& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}