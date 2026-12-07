#include <stdio.h>
#include <ctype.h>
#define N 100
char st[N]; int top = -1;
void push(char c) { st[++top] = c; }
char pop(void) { return st[top--]; }
char peek(void) { return st[top]; }
int prec(char c) {
switch (c) {
case '^': return 3;
case '*': case '/': case '%': return 2;
case '+': case '-': return 1;
}
return 0;
}
int main() {
char in[N], out[N]; int k = 0;
printf("Enter infix: ");
scanf("%s", in);
for (int i = 0; in[i]; i++) {
char c = in[i];
if (isalnum(c)) out[k++] = c;
else if (c == '(') push(c);
else if (c == ')') {
while (top != -1 && peek() != '(')
out[k++] = pop();
pop();
} else {
while (top != -1 &&
(prec(peek()) > prec(c) ||
(prec(peek()) == prec(c) && c != '^')))
out[k++] = pop();
push(c);
}
}
while (top != -1) out[k++] = pop();
out[k] = '\0';
printf("Postfix: %s\n", out);
return 0;
}
