#include "../include/List.h"
#include <string>
#include <vector>
#include <utility>


#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../include/doctest.h"

// --------------------------------------------------
// Constructors and destructor
// --------------------------------------------------

TEST_CASE("Default constructor creates an empty list") {
    List<int> list;

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("Initializer through push_back") {
    List<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    CHECK_FALSE(list.empty());
    CHECK(list.get_size() == 3);
    CHECK(list.front() == 10);
    CHECK(list.back() == 30);
}

TEST_CASE("Copy constructor creates an independent copy") {
    List<int> original;

    original.push_back(1);
    original.push_back(2);
    original.push_back(3);

    List<int> copy(original);

    REQUIRE(copy.get_size() == 3);
    CHECK(copy.at(0) == 1);
    CHECK(copy.at(1) == 2);
    CHECK(copy.at(2) == 3);

    copy.push_back(4);

    CHECK(original.get_size() == 3);
    CHECK(copy.get_size() == 4);
}

TEST_CASE("Copy constructor handles an empty list") {
    List<int> original;
    List<int> copy(original);

    CHECK(copy.empty());
    CHECK(copy.get_size() == 0);
}

TEST_CASE("Copy assignment copies elements") {
    List<int> original;
    original.push_back(10);
    original.push_back(20);

    List<int> copy;
    copy.push_back(99);

    copy = original;

    REQUIRE(copy.get_size() == 2);
    CHECK(copy.front() == 10);
    CHECK(copy.back() == 20);
}

TEST_CASE("Copy assignment handles self assignment") {
    List<int> list;
    list.push_back(1);
    list.push_back(2);

    list = list;

    REQUIRE(list.get_size() == 2);
    CHECK(list.front() == 1);
    CHECK(list.back() == 2);
}

// --------------------------------------------------
// Move semantics
// --------------------------------------------------

TEST_CASE("Move constructor transfers elements") {
    List<int> original;
    original.push_back(10);
    original.push_back(20);
    original.push_back(30);

    List<int> moved(std::move(original));

    REQUIRE(moved.get_size() == 3);
    CHECK(moved.front() == 10);
    CHECK(moved.back() == 30);

    CHECK(original.empty());
    CHECK(original.get_size() == 0);
}

TEST_CASE("Move assignment transfers elements") {
    List<int> original;
    original.push_back(5);
    original.push_back(10);

    List<int> destination;
    destination.push_back(99);

    destination = std::move(original);

    REQUIRE(destination.get_size() == 2);
    CHECK(destination.front() == 5);
    CHECK(destination.back() == 10);

    CHECK(original.empty());
}

// --------------------------------------------------
// push_back and push_front
// --------------------------------------------------

TEST_CASE("push_back adds elements to the end") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    REQUIRE(list.get_size() == 3);
    CHECK(list.front() == 1);
    CHECK(list.back() == 3);
}

TEST_CASE("push_front adds elements to the beginning") {
    List<int> list;

    list.push_front(3);
    list.push_front(2);
    list.push_front(1);

    REQUIRE(list.get_size() == 3);
    CHECK(list.front() == 1);
    CHECK(list.back() == 3);
}

TEST_CASE("push_front and push_back work on the same list") {
    List<int> list;

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);
    list.push_front(0);

    REQUIRE(list.get_size() == 4);
    CHECK(list.front() == 0);
    CHECK(list.back() == 3);
}

// --------------------------------------------------
// pop_back and pop_front
// --------------------------------------------------

TEST_CASE("pop_back removes the last element") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_back();

    REQUIRE(list.get_size() == 2);
    CHECK(list.back() == 2);
}

TEST_CASE("pop_front removes the first element") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_front();

    REQUIRE(list.get_size() == 2);
    CHECK(list.front() == 2);
}

TEST_CASE("pop_back works with one element") {
    List<int> list;
    list.push_back(42);

    list.pop_back();

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("pop_front works with one element") {
    List<int> list;
    list.push_back(42);

    list.pop_front();

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("pop_back on empty list does nothing") {
    List<int> list;

    CHECK_NOTHROW(list.pop_back());
    CHECK(list.empty());
}

TEST_CASE("pop_front on empty list does nothing") {
    List<int> list;

    CHECK_NOTHROW(list.pop_front());
    CHECK(list.empty());
}

// --------------------------------------------------
// insert
// --------------------------------------------------

TEST_CASE("insert adds an element in the middle") {
    List<int> list;

    list.push_back(1);
    list.push_back(3);

    list.insert(1, 2);

    REQUIRE(list.get_size() == 3);
    CHECK(list.at(0) == 1);
    CHECK(list.at(1) == 2);
    CHECK(list.at(2) == 3);
}

TEST_CASE("insert adds an element at the beginning") {
    List<int> list;
    list.push_back(2);
    list.push_back(3);

    list.insert(0, 1);

    REQUIRE(list.get_size() == 3);
    CHECK(list.front() == 1);
}

TEST_CASE("insert adds an element at the end") {
    List<int> list;
    list.push_back(1);
    list.push_back(2);

    list.insert(2, 3);

    REQUIRE(list.get_size() == 3);
    CHECK(list.back() == 3);
}

TEST_CASE("insert works on an empty list") {
    List<int> list;

    list.insert(0, 42);

    REQUIRE(list.get_size() == 1);
    CHECK(list.front() == 42);
    CHECK(list.back() == 42);
}

TEST_CASE("insert with invalid index throws") {
    List<int> list;
    list.push_back(1);

    CHECK_THROWS_AS(list.insert(2, 10), std::out_of_range);
}

// --------------------------------------------------
// erase
// --------------------------------------------------

TEST_CASE("erase removes an element from the middle") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.erase(1);

    REQUIRE(list.get_size() == 2);
    CHECK(list.at(0) == 1);
    CHECK(list.at(1) == 3);
}

TEST_CASE("erase removes the first element") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);

    list.erase(0);

    REQUIRE(list.get_size() == 1);
    CHECK(list.front() == 2);
}

TEST_CASE("erase removes the last element") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);

    list.erase(1);

    REQUIRE(list.get_size() == 1);
    CHECK(list.back() == 1);
}

TEST_CASE("erase removes the only element") {
    List<int> list;
    list.push_back(42);

    list.erase(0);

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("erase with invalid index throws") {
    List<int> list;
    list.push_back(1);

    CHECK_THROWS_AS(list.erase(1), std::out_of_range);
    CHECK_THROWS_AS(list.erase(10), std::out_of_range);
}

// --------------------------------------------------
// clear
// --------------------------------------------------

TEST_CASE("clear removes all elements") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.clear();

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("clear works on an empty list") {
    List<int> list;

    list.clear();

    CHECK(list.empty());
    CHECK(list.get_size() == 0);
}

TEST_CASE("list can be reused after clear") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);

    list.clear();
    list.push_back(42);

    REQUIRE(list.get_size() == 1);
    CHECK(list.front() == 42);
    CHECK(list.back() == 42);
}

// --------------------------------------------------
// Element access
// --------------------------------------------------

TEST_CASE("front returns the first element") {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    CHECK(list.front() == 10);
}

TEST_CASE("back returns the last element") {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    CHECK(list.back() == 20);
}

TEST_CASE("front and back allow modification") {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    list.front() = 100;
    list.back() = 200;

    CHECK(list.front() == 100);
    CHECK(list.back() == 200);
}

TEST_CASE("at returns elements at valid indices") {
    List<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    CHECK(list.at(0) == 10);
    CHECK(list.at(1) == 20);
    CHECK(list.at(2) == 30);
}

TEST_CASE("at allows modification") {
    List<int> list;
    list.push_back(10);

    list.at(0) = 99;

    CHECK(list.at(0) == 99);
}

TEST_CASE("at throws for invalid indices") {
    List<int> list;
    list.push_back(10);

    CHECK_THROWS_AS(list.at(1), std::out_of_range);
    CHECK_THROWS_AS(list.at(100), std::out_of_range);
}

// --------------------------------------------------
// Iterators
// --------------------------------------------------

TEST_CASE("begin and end iterate over all elements") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    std::vector<int> result;

    for (auto it = list.begin(); it != list.end(); ++it) {
        result.push_back(*it);
    }

    REQUIRE(result.size() == 3);
    CHECK(result[0] == 1);
    CHECK(result[1] == 2);
    CHECK(result[2] == 3);
}

TEST_CASE("begin equals end for an empty list") {
    List<int> list;

    CHECK(list.begin() == list.end());
}

TEST_CASE("iterators allow element modification") {
    List<int> list;

    list.push_back(1);
    list.push_back(2);

    for (auto it = list.begin(); it != list.end(); ++it) {
        *it *= 2;
    }

    CHECK(list.at(0) == 2);
    CHECK(list.at(1) == 4);
}

// --------------------------------------------------
// Different template types
// --------------------------------------------------

TEST_CASE("List works with std::string") {
    List<std::string> list;

    list.push_back("Hello");
    list.push_back("World");

    REQUIRE(list.get_size() == 2);
    CHECK(list.front() == "Hello");
    CHECK(list.back() == "World");
}

TEST_CASE("List works with double") {
    List<double> list;

    list.push_back(1.5);
    list.push_back(2.5);

    CHECK(list.front() == doctest::Approx(1.5));
    CHECK(list.back() == doctest::Approx(2.5));
}
