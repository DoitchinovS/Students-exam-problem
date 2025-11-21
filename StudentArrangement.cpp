#include "StudentArrangement.h"

bool StudentArrangement::isValidPos(const Room& currentRoom, const size_t rw, const size_t cl)const {
	return (isInsideRoom(currentRoom,rw,cl) && currentRoom.getRoomScheme()[rw][cl] == 'F');
}

bool StudentArrangement::isInsideRoom(const Room& currentRoom,const size_t rw, const size_t cl)const {
	return (rw < currentRoom.getRowCount() && cl < currentRoom.getColCount());
}

bool StudentArrangement::isPossibleToSit(const Room& currentRoom, const size_t rw, const size_t cl) const {
	if (!isValidPos(currentRoom,rw, cl))
		return false;
	if ((isInsideRoom(currentRoom,rw+1,cl+1) && currentRoom.getRoomScheme()[rw + 1][cl + 1] == 'O') ||
		(isInsideRoom(currentRoom, rw + 1, cl) && currentRoom.getRoomScheme()[rw + 1][cl] == 'O') ||
		(isInsideRoom(currentRoom, rw + 1, cl - 1) && currentRoom.getRoomScheme()[rw + 1][cl - 1] == 'O') ||
		(isInsideRoom(currentRoom, rw, cl + 1) && currentRoom.getRoomScheme()[rw][cl + 1] == 'O') ||
		(isInsideRoom(currentRoom, rw, cl-1) && currentRoom.getRoomScheme()[rw][cl - 1] == 'O') ||
		(isInsideRoom(currentRoom, rw - 1, cl) && currentRoom.getRoomScheme()[rw - 1][cl] == 'O') ||
		(isInsideRoom(currentRoom, rw - 1, cl - 1) && currentRoom.getRoomScheme()[rw - 1][cl - 1] == 'O') ||
		(isInsideRoom(currentRoom, rw - 1, cl + 1) && currentRoom.getRoomScheme()[rw - 1][cl + 1] == 'O')
		)
		return false;
	else {
		return true;
	}
}

unsigned int StudentArrangement::CountStudents(const Room& currentRoom)const {
	unsigned int counter = 0;
	for (size_t i = 0; i < currentRoom.getRowCount(); ++i) {
		for (size_t j = 0; j < currentRoom.getColCount(); ++j) {
			if (currentRoom.getRoomScheme()[i][j] == 'O')
				counter++;
		}
	}
	return counter;
}
void StudentArrangement::PlaceStudent(Room& currentRoom, const size_t rw, const size_t cl) {
	if (!isValidPos(currentRoom,rw, cl))
		return;
	currentRoom.getRoomScheme()[rw][cl] = 'O';
}
void StudentArrangement::RemoveStudent(Room& currentRoom, const size_t rw, const size_t cl) {
	if (rw<currentRoom.getRowCount() && cl<currentRoom.getColCount() && currentRoom.getRoomScheme()[rw][cl] == 'O')
		currentRoom.getRoomScheme()[rw][cl] = 'F';
}
void StudentArrangement::MaximumSeatsRoom(Room& currentRoom) {
	unsigned int NumberOfStudents = 0;
	Room Changed(currentRoom);
	for (size_t i = 0; i < currentRoom.getRowCount(); ++i) {
		for (size_t j = 0; j < currentRoom.getColCount(); ++j) {
			if (isPossibleToSit(currentRoom, i, j)) {
				PlaceStudent(currentRoom, i, j);
				MaximumSeatsRoom(currentRoom);
				if (NumberOfStudents < CountStudents(currentRoom)) {
					NumberOfStudents = CountStudents(currentRoom);
					Changed = currentRoom;
				}
				RemoveStudent(currentRoom, i, j);
			}
		}
	}
	currentRoom = Changed;
}

size_t StudentArrangement::getMaxCapacity(Room& currentRoom) {
	size_t counter = 0;
	this->MaximumSeatsRoom(currentRoom);
	for (size_t i = 0; i < currentRoom.getRowCount(); ++i) {
		for (size_t j = 0; j < currentRoom.getColCount(); ++j) {
			if (currentRoom.getRoomScheme()[i][j] == 'O')
				++counter;
		}
	}
	return counter;
}
