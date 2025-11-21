#pragma once
#include <queue>
#include "Student.h"
#include "Room.h"
#include <vector>
#include "WorkingStudents.h"
class Students {
public:
	void InitialiseQueues(const std::string& filename);
	std::queue<Student>& getSecondCourse();
	std::queue<Student>& getThirdFourthCourse();
private:
	unsigned int StudentsCount;
	std::queue<Student> SecondCourseStudents;
	std::queue<Student> ThirdFourthCourseStudents;

	void PutStudentInRoom(const WorkingStudents& currentWorking, const Student& st);
};


