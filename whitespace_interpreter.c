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

char* read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return NULL;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Allocate memory and read file
    char *content = (char*)malloc(size + 1);
    if (!content) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }
    
    fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    
    return content;
}

int main(int argc, char *argv[]) {
    const char *filename = "whitespace.ws";
    
    // Allow specifying a different file as command line argument
    if (argc > 1) {
        filename = argv[1];
    }
    
    // Read the Whitespace program from file
    char *program = read_file(filename);
    if (!program) {
        return 1;
    }
    
    printf("Whitespace Interpreter - Running '%s'\n", filename);
    printf("Enter text (Ctrl+D or Ctrl+Z to end):\n");
    
    execute_whitespace(program);
    
    free(program);
    printf("\n");
    return 0;
}
