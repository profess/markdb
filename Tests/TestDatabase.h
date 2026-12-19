#ifndef MARKSQL_TEST_DATABASE_H
#define MARKSQL_TEST_DATABASE_H

#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <unistd.h>

class TestDatabase {
public:
    explicit TestDatabase(const std::string& name)
        : path_(std::filesystem::temp_directory_path() /
                ("marksql_" + name + "_" + std::to_string(getpid()) + ".db")) {
        std::error_code error;
        std::filesystem::remove(path_, error);
        if (error) {
            throw std::runtime_error("Could not remove stale test database: " + error.message());
        }
    }

    ~TestDatabase() {
        std::error_code error;
        std::filesystem::remove(path_, error);
    }

    TestDatabase(const TestDatabase&) = delete;
    TestDatabase& operator=(const TestDatabase&) = delete;

    const std::filesystem::path& path() const {
        return path_;
    }

private:
    std::filesystem::path path_;
};

#endif // MARKSQL_TEST_DATABASE_H
