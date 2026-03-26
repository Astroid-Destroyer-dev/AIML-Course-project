#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

typedef struct {
    char *extension;
    char *folder;
} FileType;

// Comprehensive file type mapping
FileType fileTypes[] = {
    // Documents
    {".txt", "Documents"}, {".pdf", "Documents"}, {".doc", "Documents"}, {".docx", "Documents"},
    {".odt", "Documents"}, {".rtf", "Documents"},
    // Spreadsheets
    {".xls", "Spreadsheets"}, {".xlsx", "Spreadsheets"}, {".csv", "Spreadsheets"},
    // Presentations
    {".ppt", "Presentations"}, {".pptx", "Presentations"},
    // Images
    {".jpg", "Images"}, {".jpeg", "Images"}, {".png", "Images"}, {".gif", "Images"}, {".bmp", "Images"},
    {".tiff", "Images"}, {".svg", "Images"},
    // Audio
    {".mp3", "Audio"}, {".wav", "Audio"}, {".aac", "Audio"}, {".flac", "Audio"}, {".ogg", "Audio"},
    // Video
    {".mp4", "Videos"}, {".mkv", "Videos"}, {".mov", "Videos"}, {".avi", "Videos"}, {".flv", "Videos"},
    {".wmv", "Videos"},
    // Archives
    {".zip", "Archives"}, {".rar", "Archives"}, {".7z", "Archives"}, {".tar", "Archives"}, {".gz", "Archives"},
    // Code
    {".c", "Code"}, {".cpp", "Code"}, {".py", "Code"}, {".java", "Code"}, {".js", "Code"},
    {".html", "Code"}, {".css", "Code"}, {".php", "Code"}, {".rb", "Code"}, {".cs", "Code"}
};

int numFileTypes = sizeof(fileTypes)/sizeof(fileTypes[0]);

// Get file extension
const char* getFileExtension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if(!dot || dot == filename) return "";
    return dot;
}

// Get folder for a given extension
const char* getFolderForExtension(const char *ext) {
    for(int i = 0; i < numFileTypes; i++) {
        if(strcmp(ext, fileTypes[i].extension) == 0)
            return fileTypes[i].folder;
    }
    return "Unknown"; // Folder for unmatched files
}

// Get current timestamp string
void getTimestamp(char *buffer, int len) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, len, "%Y-%m-%d %H:%M:%S", t);
}

// Log messages to a file
void logMessage(const char *message) {
    FILE *logFile = fopen("file_organizer.log", "a");
    if(!logFile) {
        perror("Unable to open log file");
        return;
    }
    char timestamp[64];
    getTimestamp(timestamp, sizeof(timestamp));
    fprintf(logFile, "[%s] %s\n", timestamp, message);
    fclose(logFile);
}

// Move file to the appropriate folder
void moveFile(const char *srcDir, const char *fileName) {
    const char *ext = getFileExtension(fileName);
    const char *folder = getFolderForExtension(ext);

    char newFolder[512];
    snprintf(newFolder, sizeof(newFolder), "%s/%s", srcDir, folder);

    // Create folder if it doesn't exist
    mkdir(newFolder, 0777);

    char oldPath[512], newPath[512];
    snprintf(oldPath, sizeof(oldPath), "%s/%s", srcDir, fileName);
    snprintf(newPath, sizeof(newPath), "%s/%s", newFolder, fileName);

    // Handle duplicates by adding counter
    int counter = 1;
    char finalPath[512];
    strcpy(finalPath, newPath);
    while(access(finalPath, F_OK) == 0) {
        snprintf(finalPath, sizeof(finalPath), "%s/%s_%d%s", srcDir, strtok(strdup(fileName), "."), counter, ext);
        counter++;
    }

    if(rename(oldPath, finalPath) == 0) {
        char logMsg[1024];
        snprintf(logMsg, sizeof(logMsg), "Moved '%s' to '%s'", fileName, newFolder);
        printf("%s\n", logMsg);
        logMessage(logMsg);
    } else {
        char errMsg[1024];
        snprintf(errMsg, sizeof(errMsg), "Error moving '%s' to '%s'", fileName, newFolder);
        perror(errMsg);
        logMessage(errMsg);
    }
}

int main() {
    char dirPath[256];
    printf("Enter directory path: ");
    scanf("%255s", dirPath);

    DIR *dir = opendir(dirPath);
    if(!dir) {
        perror("Cannot open directory");
        return 1;
    }

    struct dirent *entry;
    while((entry = readdir(dir)) != NULL) {
        if(entry->d_type == DT_REG) { // Only regular files
            moveFile(dirPath, entry->d_name);
        }
    }

    closedir(dir);
    printf("File organization complete! Check 'file_organizer.log' for details.\n");
    return 0;
}