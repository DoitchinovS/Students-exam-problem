#pragma once
#include <iostream>
#include <string>

class Room {
public:
	Room(const std::string& filename);
	Room(const size_t RowCnt, const size_t ColCnt, const size_t NumBrkSeats, size_t* BrkIndc);
	Room(const Room& other); 
	Room& operator= (const Room& other);
   ~Room()noexcept;
  
   size_t getRowCount()const;
   size_t getColCount()const;
   size_t getBrokenCount()const;
   char** getRoomScheme()const;

private:
	void Free()noexcept;
	void Copy(const Room& other);
	void InitialiseRoom();

	 size_t RowCount;
	 size_t ColCount;
	 size_t NumBrokenSeats;
	size_t* BrokenIndeces;
	char** RoomScheme;
};




