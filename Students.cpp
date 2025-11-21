#include "Students.h"
#include <fstream>

void Students::InitialiseQueues(const std::string& filename) {
	std::ifstream in(filename, std::ios::in);
	if (!in.is_open()) {
		throw std::ios_base::failure("File cannot be opened!");
	}

	std::string enter;
	std::string line;

	in >> enter;
	while (enter != "end") {
		if (enter == "enter") {
			Student currentSt(in);
			if ((int)currentSt.studentCourse == 0)
				this->SecondCourseStudents.push(currentSt);
			else {
				this->ThirdFourthCourseStudents.push(currentSt);
			}
		}
		std::getline(in, line);
		in >> enter;
	}
	in.close();
}

std::queue<Student>& Students::getSecondCourse() {
	return this->SecondCourseStudents;
}

std::queue<Student>& Students::getThirdFourthCourse() {
	return this->ThirdFourthCourseStudents;
}

void Students::PutStudentInRoom(const WorkingStudents& currentWorking, const Student& st) {

}