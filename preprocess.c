#include "preprocess.h"

// prototype fn's so they dont end up in the header
char **remove_comments(char **split_src, int num_lines);
char **remove_inline_comments(char **split_src, size_t num_lines);
char **split_lines(char *text, int *num_lines);
char *remove_whitespace(const char *input_str);
char *to_lower_case(char *s);

char **preprocess(char *src, char *num_of_lines) {
    src = to_lower_case(src);
    // TODO: add a #include and #define macro
    
    int nums_lines;
    char **split_src = split_lines(src, &nums_lines);
    
    // rm starting line comments
    split_src = remove_comments(split_src, nums_lines);
    
    return split_src;
}

char **remove_comments(char **split_src, int num_lines) {
    for (size_t i = 0; i <= num_lines; i++) {
        char first_char = remove_whitespace(split_src[i])[0];
        
        if (first_char == 'c' || first_char == '*') {
            for (int j = i; j < num_lines - 1; j++) {
                split_src[j] = split_src[j + 1];
            }
            
            num_lines--;
            
            // rm the last element so that there isnt a copy
            split_src[num_lines] = NULL;
        }
    }
    
    return split_src;
}

char **remove_inline_comments(char **split_src, size_t num_lines) {
    for (size_t i = 0; i <= num_lines; i++) {
        char *current_line = split_src[i];
        
        // loop through and if the current char is the comment starter change it to end of line char
        for (size_t j = 0; j <= strlen(current_line); j++) {
            if (current_line[j] == '!') {
                current_line[j] = '\0';
                break; // no need to find any `!` after the original in the line
            }
        }
    }
    
    return split_src;
}

char *to_lower_case(char *s) {
    char *p = s;
    for (; *p != '\0'; ++p) {
        *p = tolower((unsigned char)*p); 
    }
    return s;
}

char *remove_whitespace(const char *input_str) {
    if (input_str == NULL) {
        return NULL;
    }

    size_t len = strlen(input_str);
    char *result = (char *)malloc(len + 1); // Allocate memory for the new string
    if (result == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }

    int j = 0; // Index for the result string
    for (int i = 0; i < len; i++) {
        if (!isspace((unsigned char)input_str[i])) {
            result[j++] = input_str[i];
        }
    }
    result[j] = '\0'; // Null-terminate the new string

    return result;
}

char **split_lines(char *text, int *num_lines) {
    if (text == NULL) {
        *num_lines = 0;
        return NULL;
    }

    char **lines = NULL;
    int count = 0;
    char *rest = text;
    char *token;

    // count the number of lines to allocate memory efficiently
    char *temp_text = strdup(text); // make a modifiable copy
    if (temp_text == NULL) {
        perror("strdup failed");
        return NULL;
    }
    char *temp_rest = temp_text;
    while ((token = strtok_r(temp_rest, "\n", &temp_rest)) != NULL) {
        count++;
    }
    free(temp_text); // free the temp copy

    lines = (char**)malloc(sizeof(char*) * count);
    if (lines == NULL) {
        perror("malloc failed for lines array");
        *num_lines = 0;
        return NULL;
    }

    count = 0; // reset count for filling the array
    while ((token = strtok_r(rest, "\n", &rest)) != NULL) {
        lines[count] = strdup(token); // dup each line
        if (lines[count] == NULL) {
            perror("strdup failed for line");
            // clean up previously allocated memory before returning
            for (int i = 0; i < count; i++) {
                free(lines[i]);
            }
            free(lines);
            *num_lines = 0;
            return NULL;
        }
        count++;
    }

    *num_lines = count;
    return lines;
}