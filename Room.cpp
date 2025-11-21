#include "Room.h"
#include <fstream>

Room::Room(const Room& other){
	this->Copy(other);
}

Room::~Room()noexcept {
	this->Free();
}
Room::Room(const std::string& filename) {
	std::ifstream in(filename);
	if (!in.is_open()) {
		throw std::ios_base::failure("File cannot be opened!");
	}
	size_t distractor;
	in >> this->RowCount >> this->ColCount;
	if (RowCount * ColCount > 50) {
		throw std::invalid_argument("Room capacity has to be below 50!");
	}

	in >> distractor >> distractor; //In order to skip the next two values
	in >> this->NumBrokenSeats;

	this->BrokenIndeces = new size_t[NumBrokenSeats];
	for (size_t i = 0; i < NumBrokenSeats; ++i) {
		in >> this->BrokenIndeces[i];
	}

	this->RoomScheme = new char* [RowCount];
	for (size_t i = 0; i < RowCount; ++i) {
		RoomScheme[i] = new char[ColCount];
	}
	this->InitialiseRoom();
	in.close();
}

Room::Room(const size_t RowCnt, const size_t ColCnt, const size_t NumBrkSeats, size_t* BrkIndc) {
	this->RowCount = RowCnt;
	this->ColCount = ColCnt;
	if (RowCount * ColCount > 50) {
		throw std::invalid_argument("Room capacity has to be below 50!");
	}

	this->NumBrokenSeats = NumBrkSeats;
	
	this->RoomScheme = new char* [RowCount];
	for (size_t i = 0; i < RowCount; ++i) {
		RoomScheme[i] = new char[ColCnt];
	}

	this->BrokenIndeces = new size_t[NumBrokenSeats];
	for (size_t i = 0; i < NumBrokenSeats; ++i) {
		BrokenIndeces[i] = BrkIndc[i];
	}

	this->InitialiseRoom();
}

void Room::Copy(const Room& other){
	if (other.getRowCount() * other.getRowCount() > 50) {
		throw std::invalid_argument("Room capacity has to be below 50!");
	}
	RoomScheme = new  char* [other.RowCount];
	this->RowCount = other.RowCount;
	this->ColCount = other.ColCount;
	this->NumBrokenSeats = other.NumBrokenSeats;

	for (size_t i = 0; i < RowCount; ++i) {
		RoomScheme[i] = new (std::nothrow) char[ColCount];
		for (size_t j = 0; j < ColCount; ++j) {
			RoomScheme[i][j] = other.getRoomScheme()[i][j];
		}
	}
	this->BrokenIndeces = new  size_t[NumBrokenSeats];
	for (size_t i = 0; i < NumBrokenSeats; ++i) {
		BrokenIndeces[i] = other.BrokenIndeces[i];
	}
}

Room& Room::operator= (const Room& other) {
	if (this != &other) {
		this->Copy(other);
	}
	return *this;
}


void Room::Free()noexcept {
	for (size_t i = 0; i < this->RowCount; ++i) {
		delete[] RoomScheme[i]; // deallocating each row
	}
	delete[] RoomScheme; // deallocating the array of row pointers
}

void Room::InitialiseRoom() {
	for (size_t r = 0; r < this->RowCount; ++r) {
		for (size_t cl = 0; cl < this->ColCount; ++cl) {
			this->RoomScheme[r][cl] = 'F';
		}
	}

	size_t row_to_change, col_to_change;
	for (size_t i = 0; i < NumBrokenSeats; ++i) {
		row_to_change = BrokenIndeces[i] / ColCount;
		col_to_change = BrokenIndeces[i] % ColCount;
		this->RoomScheme[row_to_change][col_to_change] = 'B';
	}
}

size_t Room::getRowCount()const {
	return this->RowCount;
}
size_t Room::getColCount()const {
	return this->ColCount;
}
size_t Room::getBrokenCount()const {
	return this->NumBrokenSeats;
}
char** Room::getRoomScheme()const {
	return this->RoomScheme;
}
