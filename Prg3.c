#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_EXPRESSION_LENGTH 512

static int is_operator(char character)
{
    return character == '+' || character == '-' ||
           character == '*' || character == '/' ||
           character == '^';
}

static int precedence(char operator)
{
    if (operator == '^') {
        return 3;
    }
    if (operator == '*' || operator == '/') {
        return 2;
    }
    return 1;
}

int main(void)
{
    char expression[MAX_EXPRESSION_LENGTH];
    char operators[MAX_EXPRESSION_LENGTH];
    char postfix[MAX_EXPRESSION_LENGTH];
    int operator_top = -1;
    int output_length = 0;
    int expecting_operand = 1;

    printf("Enter an infix expression (single-character operands): ");
    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        fprintf(stderr, "Unable to read the expression.\n");
        return 1;
    }
    if (strchr(expression, '\n') == NULL && !feof(stdin)) {
        fprintf(stderr, "Expression is too long.\n");
        return 1;
    }

    for (int i = 0; expression[i] != '\0'; i++) {
        unsigned char character = (unsigned char)expression[i];

        if (isspace(character)) {
            continue;
        }

        if (isalnum(character)) {
            if (!expecting_operand) {
                fprintf(stderr, "Invalid expression: missing operator.\n");
                return 1;
            }
            postfix[output_length++] = (char)character;
            expecting_operand = 0;
        } else if (character == '(') {
            if (!expecting_operand) {
                fprintf(stderr, "Invalid expression before '('.\n");
                return 1;
            }
            operators[++operator_top] = '(';
        } else if (character == ')') {
            if (expecting_operand) {
                fprintf(stderr, "Invalid expression before ')'.\n");
                return 1;
            }
            while (operator_top >= 0 && operators[operator_top] != '(') {
                postfix[output_length++] = operators[operator_top--];
            }
            if (operator_top < 0) {
                fprintf(stderr, "Mismatched parentheses.\n");
                return 1;
            }
            operator_top--;
            expecting_operand = 0;
        } else if (is_operator((char)character)) {
            char current = (char)character;
            if (expecting_operand) {
                fprintf(stderr, "Invalid expression: unexpected operator.\n");
                return 1;
            }

            while (operator_top >= 0 && operators[operator_top] != '(' &&
                   (precedence(operators[operator_top]) > precedence(current) ||
                    (precedence(operators[operator_top]) == precedence(current) &&
                     current != '^'))) {
                postfix[output_length++] = operators[operator_top--];
            }
            operators[++operator_top] = current;
            expecting_operand = 1;
        } else {
            fprintf(stderr, "Invalid character in expression: '%c'.\n",
                    character);
            return 1;
        }
    }

    if (output_length == 0 || expecting_operand) {
        fprintf(stderr, "Invalid or incomplete expression.\n");
        return 1;
    }

    while (operator_top >= 0) {
        if (operators[operator_top] == '(') {
            fprintf(stderr, "Mismatched parentheses.\n");
            return 1;
        }
        postfix[output_length++] = operators[operator_top--];
    }
    postfix[output_length] = '\0';

    printf("Postfix expression: %s\n", postfix);
    return 0;
}
