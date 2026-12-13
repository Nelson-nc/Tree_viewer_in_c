#include <stdio.h>
#include <string.h>
#include <dirent.h>

void print_files(const char *name, int is_dir, int indent) {
    // the weird code \e.. or \033 is called ansi code (it colors the text)
    // \e[1;34m or \033[1;34m is blue // \033[0m is color reset
    if (indent) {
        printf("%*c|_ ", indent * 2, ' ');
    }

    if (is_dir) {
        printf("\033[1;34m%s/\033[0m\n",name);
    }
    else {
        printf("%s\n", name);
    }
}

int walk(const char *path, int indent) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return 1;
    }

    struct dirent *dp;
    while ((dp = readdir(dir)) != NULL) {
        const char *name = dp->d_name;
        
        // ignore files
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue; 
        }

        if (dp->d_type == DT_DIR) {
            print_files(name, 1, indent);

            // walk sub dir
            size_t len = strlen(path) + strlen(name) + 2;
            char sub_path[len];
            snprintf(sub_path, len, "%s/%s", path, name);
            
            walk(sub_path, indent + 2);
        }
        else {
            print_files(name, 0, indent);
        }
    }

    closedir(dir);
    return 0;
}

int main(int argc, char **argv) {
    const char *path = ".";     // default path is the current dir

    if (argc > 1) {
        path = argv[1];
    }

    int err = walk(path, 0);


    return err;
}
