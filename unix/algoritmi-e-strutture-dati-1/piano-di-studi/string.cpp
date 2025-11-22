

#include <string.h>

class string {
	       char s[80];
public:
	       string(void) { s[0] = '\0'; }
	       string(char *str) {
		    strcpy(s, str);
	       }
	       string(const string& x) {
		    strcpy(s, x.s);
	       }
	       operator char* () {
		   return s;
	       }
	       string& operator = (const string &x) {
		   strcpy(s, x.s);
		   return *this;
	       }
	       char& operator [] (int i) {
		   return s[i];
	       }
	       char operator [] (int i) const {
		   return s[i];
	       }
	       int length(void) const {
		  return strlen(s);
	       }
	       friend ostream& operator << (ostream& os, const string &x) {
		   os << x.s;
		   return os;
	       }
};
