#pragma once
#include "Room.h"

class StudentArrangement {
public:
	void MaximumSeatsRoom(Room& currentRoom);
	size_t getMaxCapacity(Room& currentRoom);
private:
	bool isInsideRoom(const Room& currentRoom, const size_t rw, const size_t cl)const;
	bool isValidPos(const Room& currentRoom, const size_t rw, const size_t cl)const;
	bool isPossibleToSit(const Room& currentRoom,const size_t rw, const size_t cl)const;
	unsigned int CountStudents(const Room& currentRoom)const;
	void PlaceStudent(Room& currentRoom, const size_t rw, const size_t cl);
	void RemoveStudent(Room& currentRoom, const size_t rw, const size_t cl);
};

