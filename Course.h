#pragma once
#include <string>
#include <vector>

// Same data fields as the original CS 300 Course structure.
struct Course {
    std::string courseNumber;
    std::string courseTitle;
    std::vector<std::string> prerequisites;
};
