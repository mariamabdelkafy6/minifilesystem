#ifndef MINIFILESYSTEM_H
#define MINIFILESYSTEM_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;


struct File {
    string name;
    int size;
};

class MiniFileSystem {
private:
    vector<File> files;
    string basePath = "./myfiles/";


    void refreshFileList() {
        files.clear();


        if (!fs::exists(basePath)) {
            fs::create_directory(basePath);
            return;
        }


        for (const auto& entry : fs::directory_iterator(basePath)) {
            if (entry.is_regular_file()) {
                File f;
                f.name = entry.path().filename().string();
                f.size = static_cast<int>(fs::file_size(entry.path()));
                files.push_back(f);
            }
        }
    }

public:

    MiniFileSystem() {
        refreshFileList();
    }


    string createFile(string name, int size) {
        if (size <= 0) {
            return "Error: File size must be greater than 0!";
        }

        if (name.empty()) {
            return "Error: File name cannot be empty!";
        }


        if (name.find('/') != string::npos || name.find('\\') != string::npos) {
            return "Error: Invalid characters in file name!";
        }

        string fullPath = basePath + name;


        if (fs::exists(fullPath)) {
            return "Error: File '" + name + "' already exists!";
        }

        try {

            ofstream file(fullPath, ios::binary);
            if (!file.is_open()) {
                return "Error: Could not create file!";
            }


            vector<char> data(size, 'X');
            file.write(data.data(), size);
            file.close();

            refreshFileList();
            return "File '" + name + "' created successfully at: " + fullPath;

        } catch (const exception& e) {
            return "Error: " + string(e.what());
        }
    }

    string displayFiles() {
        refreshFileList();

        if (files.empty()) {
            return "No files found in: " + basePath;
        }

        string result = "Files in system (" + basePath + "):\n";
        result += "========================================\n";

        for (const auto& f : files) {
            result += "📄 Name: " + f.name + ", Size: " + to_string(f.size) + " bytes\n";
        }

        result += "========================================\n";
        result += "Total: " + to_string(files.size()) + " file(s)";

        return result;
    }

    string searchFile(string name) {
        refreshFileList();

        for (const auto& f : files) {
            if (f.name == name) {
                string fullPath = basePath + name;
                return "✅ File found!\n"
                       "Name: " + f.name + "\n"
                                  "Size: " + to_string(f.size) + " bytes\n"
                                             "Path: " + fullPath;
            }
        }

        return "❌ File '" + name + "' not found in: " + basePath;
    }

    string openFile(string name) {
        refreshFileList();

        string fullPath = basePath + name;

        if (!fs::exists(fullPath)) {
            return "❌ File '" + name + "' not found!";
        }

        try {
            ifstream file(fullPath, ios::binary);
            if (!file.is_open()) {
                return "❌ Could not open file: " + name;
            }

            const int previewSize = 500;
            vector<char> buffer(previewSize);
            file.read(buffer.data(), previewSize);
            int bytesRead = file.gcount();
            file.close();

            string content(buffer.data(), bytesRead);

            for (char& c : content) {
                if (c < 32 && c != '\n' && c != '\t') {
                    c = '.';
                }
            }

            string result = "📖 File opened: " + name + "\n";
            result += "Path: " + fullPath + "\n";
            result += "Size: " + to_string(fs::file_size(fullPath)) + " bytes\n";
            result += "─────────────────────────────\n";
            result += "Content preview (first " + to_string(bytesRead) + " bytes):\n";
            result += content;

            if (bytesRead == previewSize) {
                result += "\n\n... (file continues)";
            }

            return result;

        } catch (const exception& e) {
            return "❌ Error reading file: " + string(e.what());
        }
    }

    string deleteFile(string name) {
        refreshFileList();

        string fullPath = basePath + name;

        if (!fs::exists(fullPath)) {
            return "❌ File '" + name + "' not found!";
        }

        try {
            fs::remove(fullPath);
            refreshFileList();
            return "✅ File '" + name + "' deleted successfully!";

        } catch (const exception& e) {
            return "❌ Error deleting file: " + string(e.what());
        }
    }

    string getTotalSize() {
        refreshFileList();

        if (files.empty()) {
            return "No files in system.";
        }

        long long total = 0;
        for (const auto& f : files) {
            total += f.size;
        }

        string sizeStr;
        if (total < 1024) {
            sizeStr = to_string(total) + " bytes";
        } else if (total < 1024 * 1024) {
            sizeStr = to_string(total / 1024.0) + " KB";
        } else {
            sizeStr = to_string(total / (1024.0 * 1024.0)) + " MB";
        }

        return "Total size: " + sizeStr + " (" + to_string(files.size()) + " files)";
    }

    string getBasePath() const {
        return basePath;
    }
};

#endif // MINIFILESYSTEM_Hس
