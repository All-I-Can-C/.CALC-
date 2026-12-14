#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <gtk/gtk.h>

#define Pi 3.14159265358979323846f
#define E 2.71828182845904523536f

typedef struct {
    const char *name;
    bool value;
} Setting;

typedef struct {
    //struct for functions
    char name[15];
    char formula[100];
    bool active;
} CustomFunction;

void ERROR(const char *ERROR_TYPE) {

    const char *ERROR_TEXT = "Unknown error\n";
    if (strcmp(ERROR_TYPE, "inv op") == 0) {
        ERROR_TEXT = "Invalid operation\n";
    } else if (strcmp(ERROR_TYPE, "inv for") == 0) {
        ERROR_TEXT = "Invalid format\n";
    } else if (strcmp(ERROR_TYPE, "Div Zero") == 0){
        ERROR_TEXT = "Can't divide by Zero\n";
    } else if (strcmp(ERROR_TYPE, "No Zero") == 0){
        ERROR_TEXT = "This function doesn't support 0 or below\n";
    } else if (strcmp(ERROR_TYPE, "A Incompatable") == 0){
        ERROR_TEXT = " an ASIN/ACOS input must be between -1 and 1\n";
    } else if (strcmp(ERROR_TYPE, "Func not found") == 0){
        ERROR_TEXT = "Function not found.\n";
    } else if (strcmp(ERROR_TYPE, "unnatched parentheses") == 0){
        ERROR_TEXT = "Unmatched parentheses\n";
    }
    printf("ERROR: %s", ERROR_TEXT);
}

void print_output(float output, Setting settings[]) {
    printf(settings[1].value ? "%e\n" : settings[2].value ? "%f\n" : "%g\n", output);
}

// Converts a string like "3.5", "pi", or "e" into a float.
// Returns true if valid, false if invalid text.
bool parse_value(const char *token, float *last_ans, bool has_x, float x_val, float *result) {
    if (strcmp(token, "pi") == 0) {
        *result = Pi;
        return true;
    } else if (strcmp(token, "e") == 0) {
        *result = E;
        return true;
    } else if (strcmp(token, "ans") == 0) {
        *result = *last_ans;
        return true;
    } else if (has_x && strcmp(token, "x") == 0) {
        *result = x_val;
        return true;
    }
    // Otherwise, try reading it as a normal number
    char *endptr;
    *result = strtof(token, &endptr);

    // Valid only if at least one character was read AND no trailing junk remains
    return (endptr != token && *endptr == '\0');
}

int split_tokens(char temp[], char *tokens[], int max_tokens) {
    int count = 0;
    char *piece = strtok(temp, " ");
    while (piece != NULL && count < max_tokens) {
        tokens[count] = piece;
        count++;
        piece = strtok(NULL, " ");
    }
    return count;
}

bool calculate(float value1, bool has_input_2, float value2, char *op, Setting settings[], float *last_ans) {

    float output = 0.0f;


    if (!has_input_2){
        if (strcmp(op, "sqrt") == 0) {
            if (value1 >= 0) {
                output = sqrtf(value1);
                float *output_ptr = &output;
                *last_ans = *output_ptr;
                return true;
            } else {
                ERROR("No Zero");
                return false;
            }
        } else if (strcmp(op, "sin") == 0){
            float angle = settings[0].value ? (value1 * (Pi / 180.0f)) : value1;
            output = sinf(angle);
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } else if (strcmp(op, "cos") == 0){
            float angle = settings[0].value ? (value1 * (Pi / 180.0f)) : value1;
            output = cos(angle);
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } else if (strcmp(op, "tan") == 0){
            float angle = settings[0].value ? (value1 * (Pi / 180.0f)) : value1;
            output = tanf(angle);
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } else if (strcmp(op, "asin") == 0) {
            if (value1 >= -1.0f && value1 <= 1.0f) {
                output = asinf(value1);

                if (settings[0].value == true) {
                    output = output * (180.0f / Pi);
                }
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
            } else {
                ERROR("A Incompatable");
                return false;
            }
        } else if (strcmp(op, "acos") == 0) {
            if (value1 >= -1.0f && value1 <= 1.0f) {
                output = acosf(value1);

                if (settings[0].value == true) {
                    output = output * (180.0f / Pi);
                }
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
            } else {
                ERROR("A Incompatable");
                return false;
            }
        } else if (strcmp(op, "ln") == 0) {
            if (value1 > 0) {
                output = logf(value1);
                float *output_ptr = &output;
                *last_ans = *output_ptr;
                return true;
            } else {
                ERROR("No Zero");
                return false;
            }
        } else if (strcmp(op, "log") == 0) {
            if (value1 > 0) {
                output = log10f(value1);
                float *output_ptr = &output;
                *last_ans = *output_ptr;
                return true;
            } else {
                ERROR("No Zero");
                return false;
            }
        } else if (strcmp(op, "abs") == 0) {
            output = fabsf(value1);
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } else {
            ERROR("inv op");
            return false;
        }
        float *output_ptr = &output;
        *last_ans = *output_ptr;
    }
        // Check for trailing junk with " %c" so malformed inputs fail cleanly
    else if (has_input_2) {
        if (strcmp(op, "+") == 0) {
            output = value1 + value2;
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            
            return true;
        } if (strcmp(op, "-") == 0) {
            output = value1 - value2;
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } if (strcmp(op, "*") == 0) {
            output = value1 * value2;
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } if (strcmp(op, "/") == 0) {
            if (value2 == 0) {
                ERROR("Div Zero");
                return false;
            } else {
                output = value1 / value2;
                float *output_ptr = &output;
                *last_ans = *output_ptr;
                return true;
            }
        } if (strcmp(op, "^") == 0) {
            output = powf(value1, value2);
            float *output_ptr = &output;
            *last_ans = *output_ptr;
            return true;
        } else{
            ERROR("inv op");
            return false;
        }
            

    }
    return false;
}

bool is_single_op(const char *token) {
    const char *funcs[] = {"sqrt", "sin", "cos", "tan", "asin", "acos", "ln", "log", "abs"};
    int num_funcs = sizeof(funcs) / sizeof(funcs[0]);

    for (int i = 0; i < num_funcs; i++) {
        if (strcmp(token, funcs[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool PEMDAS_classification(char *tokens[], int *count, Setting settings[], float *last_ans) {
    while (*count > 1) {
        int location = 0;
        int p_count = 0;
        int highest_op_location = 0;
        char step_results[100][32];
        int step = 0;
        for (int j = 0; j < *count; j++) {
            printf("token %d is: %s\n", j, tokens[j]);
            bool single_op = false;
            for (int i = 0; i < *count; i++) {
                if (strcmp(tokens[i], "(") == 0) {
                    // Handle opening parenthesis
                    if (strcmp(tokens[i + 2], ")") == 0){
                        tokens[i] = tokens[i + 1];

                        for (int j = i + 3; j < *count; j++) {
                            tokens[j - 2] = tokens[j];
                        }
                        *count -= 2; // Adjust the total token count after removing the parenthesis pair
                    } else {
                        location = i;
                        p_count++;
                        highest_op_location = 0;
                    }
                }
                else if (strcmp(tokens[i], ")") == 0) {
                    // Handle closing parenthesis
                    p_count--;
                }
                else if (is_single_op(tokens[i]) > 1) {
                    // Handle other tokens
                    highest_op_location = i;
                    single_op = true;
                }
                else if ((strcmp(tokens[i], "^") == 0) || (strcmp(tokens[i], "sqrt") == 0)) {
                    highest_op_location = i;

                } else if ((strcmp(tokens[i], "*") == 0) || (strcmp(tokens[i], "/") == 0)) {
                    highest_op_location = i;

                } else if ((strcmp(tokens[i], "+") == 0) || (strcmp(tokens[i], "-") == 0)) {
                    highest_op_location = i;
                }
                if (p_count < 0) {
                    ERROR("unnatched parentheses");
                    return false; // Unmatched closing parenthesis
                }
            }
            if (p_count != 0) {
                ERROR("unnatched parentheses");
                return false; // Unmatched opening parenthesis
            }
            if (highest_op_location > 0) {
                // Perform the operation at the highest precedence location
                char *endptr;
                float val1 = strtof(tokens[highest_op_location-1], &endptr);
                if (single_op) {
                    // Example: ["sin", "90"] -> ["1"] (replaces 2 tokens with 1)
                    float val1 = strtof(tokens[highest_op_location + 1], NULL);
                    if (!calculate(val1, false, 0, tokens[highest_op_location], settings, last_ans)) {
                        return false;
                    }

                    // Save result as a string and overwrite the operator slot
                    snprintf(step_results[step], sizeof(step_results[step]), "%g", *last_ans);
                    tokens[highest_op_location] = step_results[step++];

                    // Shift remaining tokens left by 1
                    for (int k = highest_op_location + 2; k < *count; k++) {
                    tokens[k - 1] = tokens[k];
                }
                *count -= 1; // 2 tokens became 1
                } else {
                    // Example: ["3", "*", "4"] -> ["12"] (replaces 3 tokens with 1)
                    float val1 = strtof(tokens[highest_op_location - 1], NULL);
                    float val2 = strtof(tokens[highest_op_location + 1], NULL);
                    if (!calculate(val1, true, val2, tokens[highest_op_location], settings, last_ans)) {
                        return false;
                    }
                    // Save result as a string and overwrite the left number slot
                    snprintf(step_results[step], sizeof(step_results[step]), "%g", *last_ans);
                    tokens[highest_op_location - 1] = step_results[step++];

                    // Shift remaining tokens left by 2
                    for (int k = highest_op_location + 2; k < *count; k++) {
                    tokens[k - 2] = tokens[k];
                    }
                    *count -= 2; // 3 tokens became 1
                }

            }
        }
    }
    print_output(*last_ans, settings);
    return true;
}

bool run_expression(char *token_input, bool has_x, float x_val, float *last_ans, Setting settings[]) {
    char *tokens[100] = {NULL};
    char formatted_tokens[100][32]; // Lives for the entire function
    int count = split_tokens(token_input, tokens, 100);

    for (int i = 0; i < count; i++) {
        float val;
        if (parse_value(tokens[i], last_ans, has_x, x_val, &val)) {
            snprintf(formatted_tokens[i], sizeof(formatted_tokens[i]), "%g", val);
            tokens[i] = formatted_tokens[i];
        }
    }
    printf("entered PEMDAS\n");
    return PEMDAS_classification(tokens, &count, settings, last_ans);
}

int main(void) {
    Setting settings[] = {
        {"Rad_to_deg", true},
        {"Always_Sci", false},
        {"No_sci", false}
    };
    CustomFunction funcs[10] = {0}; // Holds up to 10 saved functions
    int max_funcs = 10;
    int num_settings = sizeof(settings) / sizeof(settings[0]);

    float last_ans = 0.0f; // Outside while(1) so it persists across equations
    char input[100] = "";

    while (1) {
        

        printf("enter your equation: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\r\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        
        if (strcmp(input, "status") == 0) {
            for (int i = 0; i < num_settings; i++) {
                printf("%s is %s\n", settings[i].name, settings[i].value ? "ON" : "OFF");
            }
        }else if (strcmp(input, "function") == 0){
            char functions_input[100] = "";
            while (1) {
               printf("enter your function action: ");

                if (fgets(functions_input, sizeof(functions_input), stdin) == NULL) {
                    break;
                }

                functions_input[strcspn(functions_input, "\r\n")] = '\0';

                if (strcmp(functions_input, "exit") == 0) {
                    break;
                } if (strcmp(functions_input, "make") == 0) {
                    int slot = -1;
                    for (int i = 0; i < max_funcs; i++) {
                        if (!funcs[i].active) {
                            slot = i;
                            break;
                        }
                    }
                    if (slot == -1) {
                        printf("ERROR: Function memory full\n");
                        continue;
                    }
                    printf("Type in your function name: ");
                    if (fgets(funcs[slot].name, sizeof(funcs[slot].name), stdin) == NULL) break;
                    funcs[slot].name[strcspn(funcs[slot].name, "\r\n")] = '\0';

                    printf("type in your function equation: ");
                    if (fgets(funcs[slot].formula, sizeof(funcs[slot].formula), stdin) == NULL) break;
                    funcs[slot].formula[strcspn(funcs[slot].formula, "\r\n")] = '\0';

                    funcs[slot].active = true;
                    printf("Saved function '%s' to slot %d!\n", funcs[slot].name, slot);
                    
               } if (strcmp(functions_input, "run") == 0) {
                    char function_name[15];
                    printf("enter function name: ");

                    if (fgets(function_name, sizeof(function_name), stdin) == NULL) break;
                    function_name[strcspn(function_name, "\r\n")] = '\0';

                    int slot = -1;
                    for (int i = 0; i < max_funcs; i++) {
                        if (strcmp(funcs[i].name, function_name) == 0 && funcs[i].active){
                            slot = i;
                            break;
                        }
                    }  if (slot == -1) {
                        ERROR("Func not found");
                        continue;
                    }
                    printf("enter x value: ");
                    char x_str[15] = "";
                    float x = 0.0f;
                    if (fgets(x_str, sizeof(x_str), stdin) == NULL) break;
                    x_str[strcspn(x_str, "\r\n")] = '\0';
                    float *last_ans_pointer = &last_ans;

                    if (!parse_value(x_str, last_ans_pointer, false, x, &x)) {
                        ERROR("inv for");
                        continue;
                    }
                    char expression[100];
                    strcpy(expression, funcs[slot].formula);
                    run_expression(expression, true, x, last_ans_pointer, settings);
                        
                } if (strcmp(functions_input, "delete") == 0) {
                    char function_name[15];
                    printf("enter function name: ");
                    bool found = false;
                    if (fgets(function_name, sizeof(function_name), stdin) == NULL) break;
                    function_name[strcspn(function_name, "\r\n")] = '\0';
                    for (int i = 0; i < max_funcs; i++) {
                        if (strcmp(funcs[i].name, function_name) == 0 && funcs[i].active) {
                            funcs[i].active = false;
                            funcs[i].name[0] = '\0';
                            funcs[i].formula[0] = '\0';
                            found = true;
                            printf("deleted function %s\n", function_name);
                            break;
                        }
                    } if (!found) { 
                        ERROR("Func not found");
                    }
                }

            }
        }else if (strcmp(input, "settings") == 0){
            char settings_input[100] = "";
            while (1) {
               printf("enter your setting: ");

                if (fgets(settings_input, sizeof(settings_input), stdin) == NULL) {
                    break;
                }

                settings_input[strcspn(settings_input, "\r\n")] = '\0';
                char setting_to_change[15] = "";
                int setting_mode = 0;
                
                if (sscanf(settings_input, "%14s %d", setting_to_change, &setting_mode) == 2) {
                    for (int i = 0; i < num_settings; i++) {
                        if (strcmp(setting_to_change, settings[i].name) == 0) {
                            settings[i].value = (setting_mode != 0);
                        }
                    }
                }

                for (int i = 0; i > num_settings; i++){
                    if (strcmp(setting_to_change, settings[i].name)){
                        settings[i].value = setting_mode;
                    }
                }
            }
        } else {
            float *last_ans_pointer = &last_ans;
            if (!run_expression(input, false, 0, last_ans_pointer, settings)) {
                ERROR("inv for");
            }
        }
    }
    return 0;
}
