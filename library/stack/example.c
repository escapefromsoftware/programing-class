#include "stack.h"

STACK(st);
int main(void){
    st.push(3); st.push(8); st.push(5);
    while (!st.empty()){ printf("%d ", st.top()); st.pop(); }
    printf("\n"); st.destroy(); return 0;
}
