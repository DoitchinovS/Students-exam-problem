#include "WorkingStudents.h"

bool WorkingStudents::isRoomFull()const {
	return (size >= capacity);
}

void WorkingStudents::AddStudent(const Student& newst){
	if (isRoomFull()) {
		return;
	}
	Node* curr=this->first;
	while (newst.MinutesToWork <= curr->st.MinutesToWork) {
		curr = curr->next;
	}


}

