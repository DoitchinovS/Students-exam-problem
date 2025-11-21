#pragma once
#include "Student.h"
#include "Lecturer.h"
#include "StudentArrangement.h"

struct Node {
	Student st;
	Node* next;
};


class WorkingStudents {
public:
	WorkingStudents(StudentArrangement& currentArrangement, Room& currentRoom): 
		capacity(currentArrangement.getMaxCapacity(currentRoom)){
		this->size = 0;
		first = nullptr;
	}

	bool isRoomFull()const;
private:
	void AddStudent(const Student& st);
	void TurnInStudent(const Student& st, Lecturer& prof);

	//TODO: Determine which structure is the most appropriate one
	Node* first;
	size_t size;
	const size_t capacity;
};


