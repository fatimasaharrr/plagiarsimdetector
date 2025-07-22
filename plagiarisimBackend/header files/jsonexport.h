#ifndef JSONEXPORT_H
#define JSONEXPORT_H

#include <string>
#include <vector>
#include "Student.h"

void exportDocumentsToJSON(const std::vector<Student>& students, const std::string& filename);

#endif // JSONEXPORT_H
