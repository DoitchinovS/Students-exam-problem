#pragma once
#include <string>
#include <cstddef>


enum class Course {
	Second,
	Third,
	Fourth
};

struct Student {
	Student(std::ifstream& in);
	unsigned int MinutesToEnter;
	unsigned short facultyNumber; //if the fn is 256, it will simply be treated as a zero
	unsigned int MinutesToWork;
	Course studentCourse;
	unsigned int CalculateTimeToFinish()const;
};



