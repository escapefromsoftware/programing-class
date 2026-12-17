#include "cpp_string.h"

STRING(s);
int main(void){
    s.assign("Hello"); s.append(" C(Cpp)");
    printf("%s (%zu bytes)\n", s.c_str(), s.size());
    s.to_upper(); printf("%s\n", s.c_str());
    s.assign("repaper"); printf("palindrome: %d\n", s.is_palindrome());
    s.destroy(); return 0;
}
