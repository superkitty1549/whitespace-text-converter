#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACK_SIZE 1024
#define HEAP_SIZE 1024

typedef struct {
    int data[STACK_SIZE];
    int top;
} Stack;

typedef struct {
    int data[HEAP_SIZE];
} Heap;

void push(Stack *s, int val) {
    if (s->top < STACK_SIZE - 1) {
        s->data[++s->top] = val;
    }
}

int pop(Stack *s) {
    if (s->top >= 0) {
        return s->data[s->top--];
    }
    return 0;
}

int peek(Stack *s) {
    if (s->top >= 0) {
        return s->data[s->top];
    }
    return 0;
}

void execute_whitespace(const char *code) {
    Stack stack = { .top = -1 };
    Heap heap = {0};
    int pc = 0;
    int len = strlen(code);
    int labels[100] = {0};
    int call_stack[100];
    int call_top = -1;
    
    // Parse labels first
    for (int i = 0; i < len; i++) {
        if (code[i] == '\n' && i > 1 && code[i-1] == ' ' && code[i-2] == '\n') {
            // Label definition
            int label = 0;
            int j = i + 1;
            while (j < len && code[j] != '\n') {
                label = label * 2 + (code[j] == '\t' ? 1 : 0);
                j++;
            }
            labels[label] = j + 1;
        }
    }
    
    while (pc < len) {
        // Stack manipulation
        if (code[pc] == ' ') {
            pc++;
            if (pc >= len) break;
            
            if (code[pc] == ' ') {
                // Push number
                pc++;
                int sign = (code[pc] == ' ') ? 1 : -1;
                pc++;
                int num = 0;
                while (pc < len && code[pc] != '\n') {
                    num = num * 2 + (code[pc] == '\t' ? 1 : 0);
                    pc++;
                }
                push(&stack, sign * num);
                pc++;
            } else if (code[pc] == '\n' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Duplicate
                    push(&stack, peek(&stack));
                } else if (code[pc] == '\t') {
                    // Swap
                    int a = pop(&stack);
                    int b = pop(&stack);
                    push(&stack, a);
                    push(&stack, b);
                } else if (code[pc] == '\n') {
                    // Discard
                    pop(&stack);
                }
                pc++;
            }
        }
        // Arithmetic
        else if (code[pc] == '\t' && pc + 1 < len && code[pc+1] == ' ') {
            pc += 2;
            if (pc >= len) break;
            
            if (code[pc] == ' ' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Add
                    int b = pop(&stack);
                    int a = pop(&stack);
                    push(&stack, a + b);
                } else if (code[pc] == '\t') {
                    // Subtract
                    int b = pop(&stack);
                    int a = pop(&stack);
                    push(&stack, a - b);
                }
                pc++;
            }
        }
        // Heap access
        else if (code[pc] == '\t' && pc + 1 < len && code[pc+1] == '\t') {
            pc += 2;
            if (pc >= len) break;
            
            if (code[pc] == ' ') {
                // Store
                int val = pop(&stack);
                int addr = pop(&stack);
                if (addr >= 0 && addr < HEAP_SIZE) {
                    heap.data[addr] = val;
                }
            } else if (code[pc] == '\t') {
                // Retrieve
                int addr = pop(&stack);
                if (addr >= 0 && addr < HEAP_SIZE) {
                    push(&stack, heap.data[addr]);
                }
            }
            pc++;
        }
        // I/O
        else if (code[pc] == '\t' && pc + 1 < len && code[pc+1] == '\n') {
            pc += 2;
            if (pc >= len) break;
            
            if (code[pc] == ' ' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Output character
                    printf("%c", (char)pop(&stack));
                    fflush(stdout);
                } else if (code[pc] == '\t') {
                    // Output number
                    printf("%d", pop(&stack));
                    fflush(stdout);
                }
                pc++;
            } else if (code[pc] == '\t' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Read character
                    int addr = pop(&stack);
                    int ch = getchar();
                    if (addr >= 0 && addr < HEAP_SIZE) {
                        heap.data[addr] = ch;
                    }
                }
                pc++;
            }
        }
        // Flow control
        else if (code[pc] == '\n') {
            pc++;
            if (pc >= len) break;
            
            if (code[pc] == ' ' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Label - skip
                    while (pc < len && code[pc] != '\n') pc++;
                    pc++;
                } else if (code[pc] == '\t') {
                    // Call subroutine
                    int label = 0;
                    pc++;
                    while (pc < len && code[pc] != '\n') {
                        label = label * 2 + (code[pc] == '\t' ? 1 : 0);
                        pc++;
                    }
                    call_stack[++call_top] = pc + 1;
                    pc = labels[label];
                } else if (code[pc] == '\n') {
                    // Jump
                    int label = 0;
                    pc++;
                    while (pc < len && code[pc] != '\n') {
                        label = label * 2 + (code[pc] == '\t' ? 1 : 0);
                        pc++;
                    }
                    pc = labels[label];
                }
            } else if (code[pc] == '\t' && pc + 1 < len) {
                pc++;
                if (code[pc] == ' ') {
                    // Jump if zero
                    int label = 0;
                    pc++;
                    while (pc < len && code[pc] != '\n') {
                        label = label * 2 + (code[pc] == '\t' ? 1 : 0);
                        pc++;
                    }
                    if (pop(&stack) == 0) {
                        pc = labels[label];
                    } else {
                        pc++;
                    }
                } else if (code[pc] == '\t') {
                    // Jump if negative
                    int label = 0;
                    pc++;
                    while (pc < len && code[pc] != '\n') {
                        label = label * 2 + (code[pc] == '\t' ? 1 : 0);
                        pc++;
                    }
                    if (pop(&stack) < 0) {
                        pc = labels[label];
                    } else {
                        pc++;
                    }
                }
            } else if (code[pc] == '\n' && pc + 1 < len) {
                pc++;
                if (code[pc] == '\n') {
                    // End program
                    return;
                } else if (code[pc] == '\t') {
                    // Return from subroutine
                    if (call_top >= 0) {
                        pc = call_stack[call_top--];
                    }
                }
                pc++;
            }
        }
        else {
            pc++;
        }
    }
}

int main() {
    // The Whitespace program (lowercase to uppercase converter)
    const char *program = 
        "\n   \t  \t \t\t\n"  // Label 0 (loop start)
        "\t\n\t \n"           // Read character to heap[0]
        "\t\t\t\n"            // Retrieve heap[0]
        "   \t\n"             // Push 1
        "\t   \t\n"           // Subtract (to check for EOF which is typically -1 or less)
        "\n\t  \t \t\t\n"     // Jump if negative to label 1 (exit)
        "\t\t\t\n"            // Retrieve heap[0]
        "   \t\t    \t\n"     // Push 97 (lowercase 'a')
        "\t   \t\n"           // Subtract
        "   \n "              // Duplicate
        "\n\t\t \t \t\t\n"    // Jump if negative to label 2 (not lowercase)
        "   \t\t \t \t\n"     // Push 25 (range for lowercase)
        "\t   \t\n"           // Subtract
        "\n\t \t\t  \t\n"     // Jump if positive to label 3 (not lowercase)
        "\t\t\t\n"            // Retrieve heap[0]
        "   \t     \n"        // Push 32
        "\t   \t\n"           // Subtract (convert to uppercase)
        "\t\n  \n"            // Output character
        "\n \n\t  \t \t\t\n"  // Jump to label 0 (loop)
        "\n  \t\t  \t\n"      // Label 3 (not lowercase)
        "\n  \t \t\t\n"       // Label 2 (not lowercase)
        "\t\t\t\n"            // Retrieve heap[0]
        "\t\n  \n"            // Output character
        "\n \n\t  \t \t\t\n"  // Jump to label 0 (loop)
        "\n  \t \t\t\n"       // Label 1 (exit)
        "\n\n\n";             // End program
    
    printf("Whitespace Lowercase to Uppercase Converter\n");
    printf("Enter text (Ctrl+D or Ctrl+Z to end):\n");
    
    execute_whitespace(program);
    
    printf("\n");
    return 0;
}
