#ifndef BUSQUEDACADENAS_H_INCLUDED
#define BUSQUEDACADENAS_H_INCLUDED

#include <string>
#include <vector>

void computeLPSArray(const std::string& pat, int M, std::vector<int>& lps);
bool buscarKMP(const std::string& txt, const std::string& pat);

#endif // BUSQUEDACADENAS_H_INCLUDED
