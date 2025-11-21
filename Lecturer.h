#pragma once
#include <stack>
#include <string>
struct Lecturer {
	Lecturer(const std::string& filename);
	unsigned int MinutesLate;
	unsigned int MinutesToAssess;
	std::stack<unsigned short> ExamsToAssess; // the only thing that is taken into account is the faculty number
	std::stack<unsigned short> ExamsToReturn;

	void TakeExamToAssess();
	void CalculateTimeAssessment();
};


