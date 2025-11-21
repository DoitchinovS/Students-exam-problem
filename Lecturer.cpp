#include "Lecturer.h"
#include <fstream>

Lecturer::Lecturer(const std::string& filename) {
	std::ifstream in(filename);
	if (!in.is_open()) {
		throw std::ios_base::failure("File cannot be opened!");
	}
	size_t distractor;
	in >> distractor >> distractor;
	in >> this->MinutesLate >> this->MinutesToAssess;
	in.close();
}

void Lecturer::CalculateTimeAssessment() {

}


