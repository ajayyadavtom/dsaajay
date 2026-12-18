#include <stdio.h>
#include <ctype.h>

#define MAX 100

char brackStack[MAX];
int bTop = -1;

char opStack[MAX];
int oTop = -1;

void pushBrack(char c) { brackStack[++bTop] = c; }
char popBrack() { return brackStack[bTop--]; }

void pushOp(char c) { opStack[++oTop] = c; }
char popOp() { return opStack[oTop--]; }
char peekOp() { return opStack[oTop]; }

int isOperand(char c) { return isalnum(c); }
int isOperator(char c) { return c=='+'||c=='-'||c=='*'||c=='/'||c=='%'||
c=='^'; }
int isOpen(char c) { return c=='('||c=='{'||c=='['; }
int isClose(char c) { return c==')'||c=='}'||c==']'; }

int matches(char open, char close) {
    return (open=='(' && close==')') || (open=='{' && close=='}') ||
(open=='[' && close==']');

}

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

// Validate bracket nesting and operator/operand placement.
// lastType: 0 = start, 1 = operand/closed-bracket, 2 = operator, 3 = open bracket
int validate(char *exp) {
    bTop = -1;
    int lastType = 0;
    for (int i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];
        if (isOperand(c)) {
            lastType = 1;
        } else if (isOperator(c)) {
            if (lastType == 0 || lastType == 2 || lastType == 3) return 0; // no left operand
            lastType = 2;
        } else if (isOpen(c)) {
            pushBrack(c);
            lastType = 3;
        } else if (isClose(c)) {
            if (lastType == 2 || lastType == 3) return 0;   // no right operand / empty brackets
            if (bTop == -1) return 0;                       // no open bracket to close
            char open = popBrack();
            if (!matches(open, c)) return 0;                // wrong type or wrong order
            lastType = 1;
        } else {
            return 0; // invalid character
        }
    }
    if (lastType == 2 || lastType == 3) return 0; // ends with operator / unclosed bracket
    if (bTop != -1) return 0;                     // some bracket never closed
    return 1;
}

void infixToPostfix(char *exp, char *result) {
    oTop = -1;
    int j = 0;
    for (int i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];
        if (isOperand(c)) {
            result[j++] = c;
        } else if (isOpen(c)) {
            pushOp(c);
        } else if (isClose(c)) {
            while (oTop != -1 && !isOpen(peekOp()))
                result[j++] = popOp();

            popOp(); // discard the matching open bracket
        } else if (isOperator(c)) {
            while (oTop != -1 && isOperator(peekOp()) &&
                  (precedence(peekOp()) > precedence(c) ||
                  (precedence(peekOp()) == precedence(c) && c != '^')))
                result[j++] = popOp();
            pushOp(c);
        }
    }
    while (oTop != -1)
        result[j++] = popOp();
    result[j] = '\0';
}

int main() {
    char exp[MAX], postfix[MAX];
    printf("Enter infix expression (no spaces): ");
    scanf("%s", exp);

    if (!validate(exp)) {
        printf("Invalid expression!\n");
        return 0;
    }
    printf("Expression is valid.\n");
    infixToPostfix(exp, postfix);
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
