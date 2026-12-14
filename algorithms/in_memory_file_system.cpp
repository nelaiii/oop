#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

// Узел файловой системы может быть каталогом или файлом.
class FileNode {
public:
    bool isFile;
    string content;
    map<string, FileNode*> children;

    FileNode() : isFile(false) {}

    ~FileNode() {
        for (auto& child : children) delete child.second;
    }
};

class FileSystem {
    FileNode* root;

    vector<string> splitPath(const string& path) const {
        vector<string> parts;
        string part;
        stringstream stream(path);
        while (getline(stream, part, '/')) {
            if (!part.empty()) parts.push_back(part);
        }
        return parts;
    }

    FileNode* findNode(const vector<string>& parts) const {
        FileNode* current = root;
        for (const string& part : parts) {
            auto it = current->children.find(part);
            if (it == current->children.end()) return nullptr;
            current = it->second;
        }
        return current;
    }

public:
    FileSystem() { root = new FileNode(); }
    ~FileSystem() { delete root; }

    vector<string> ls(const string& path) const {
        vector<string> parts = splitPath(path);
        FileNode* node = findNode(parts);
        if (node == nullptr) return {};

        if (node->isFile) {
            return { parts.back() };
        }

        vector<string> result;
        for (const auto& child : node->children)
            result.push_back(child.first);
        return result;
    }

    void mkdir(const string& path) {
        vector<string> parts = splitPath(path);
        FileNode* current = root;

        for (const string& part : parts) {
            if (current->children.find(part) == current->children.end())
                current->children[part] = new FileNode();
            current = current->children[part];
        }
    }

    void addContentToFile(const string& filePath, const string& content) {
        vector<string> parts = splitPath(filePath);
        if (parts.empty()) return;

        FileNode* current = root;
        for (int i = 0; i < (int)parts.size(); i++) {
            const string& part = parts[i];

            if (current->children.find(part) == current->children.end())
                current->children[part] = new FileNode();

            current = current->children[part];
            if (i == (int)parts.size() - 1) current->isFile = true;
        }

        current->content += content;
    }

    string readContentFromFile(const string& filePath) const {
        FileNode* node = findNode(splitPath(filePath));
        if (node == nullptr || !node->isFile) return "";
        return node->content;
    }
};

int main() {
    FileSystem fileSystem;
    fileSystem.mkdir("/documents/notes");
    fileSystem.addContentToFile("/documents/notes/plan.txt", "План проекта");
    fileSystem.addContentToFile("/documents/notes/plan.txt", " — версия 2");

    cout << "Содержимое файла: "
         << fileSystem.readContentFromFile("/documents/notes/plan.txt") << endl;

    cout << "Файлы в каталоге notes: ";
    for (const string& name : fileSystem.ls("/documents/notes"))
        cout << name << " ";
    cout << endl;
    return 0;
}
