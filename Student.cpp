#include "Student.h"
#include <fstream>

Student::Student(std::ifstream& in) {
	
	if (!in.is_open()) {
		throw std::ios_base::failure("File cannot be opened!");
	}
	char c;
	
	in >> this->MinutesToEnter >>this->facultyNumber >> this->MinutesToWork;
	if (facultyNumber == 256)
		facultyNumber = 0;

	in.seekg(1, std::ios::cur); //Skipping the interval
	c = in.get();

	if (c == '2') {			//Perhaps we should set the pointer off with one position
		this->studentCourse = Course::Second;
	}

	else if (c == '3') {
		this->studentCourse = Course::Third;
	}
	else if (c == '4') {
		this->studentCourse = Course::Fourth;
	}
	else {
		throw std::invalid_argument("Invalid student course!");
	}
	
}

unsigned int Student::CalculateTimeToFinish()const {
	return (this->MinutesToEnter + this->MinutesToWork);
}



