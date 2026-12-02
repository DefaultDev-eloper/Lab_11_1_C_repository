#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

bool FileExists(const char* fname);
void PrintTXT(const char* fname);
bool IncludeChar(const char* fname, const char c);
bool HasAllLetters(const char* fname);

int main() {
	char fname[100];
	cout << "enter file name: "; cin >> fname;

	if (!FileExists(fname)) {
		cerr << "file \"" << fname << "\" not found" << endl;
		return 1;
	}
	
	PrintTXT(fname);

	if (HasAllLetters(fname))
		cout << "the file contains all letters of \"while\"" << endl;
	else
		cout << "the file does not contain all letters of \"while\"" << endl;

	return 0;
}

bool FileExists(const char* fname) {
	FILE* f = fopen(fname, "r");
	if (f == NULL)
		return false;
	fclose(f);
	return true;
}

void PrintTXT(const char* fname) {
	FILE* f = fopen(fname, "r");
	if (f == NULL)
		return;
	char s[256];
	while (fgets(s, sizeof(s), f) != NULL)
		cout << s;
	cout << endl << endl;
	fclose(f);
}

bool IncludeChar(const char* fname, const char c) {
	FILE* f = fopen(fname, "r");
	if (f == NULL)
		return false;
	char s[256];
	while (fgets(s, sizeof(s), f) != NULL)
		if (strchr(s, c) != NULL) {
			fclose(f);
			return true;
		}
	fclose(f);
	return false;
}

bool HasAllLetters(const char* fname) {
	const char* letters = "while";
	for (int i = 0; letters[i] != '\0'; i++)
		if (!IncludeChar(fname, letters[i]))
			return false;
	return true;
}