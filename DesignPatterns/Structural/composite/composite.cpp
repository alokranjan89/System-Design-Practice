#include <iostream>
#include <vector>
using namespace std;

class FileSystem
{
public:
    virtual void show() = 0;
    virtual ~FileSystem() {};
};

class File : public FileSystem
{
private:
    string name;

public:
    File(string name)
    {
        this->name = name;
    }
    void show() override
    {
        cout << "File:" << name << endl;
    }
};

class Folder : public FileSystem
{
    string name;
    vector<FileSystem *> children;

public:
    Folder(string name)
    {
        this->name = name;
    }

    void add(FileSystem *item)
    {
        children.push_back(item);
    }
    void show() override
    {
        cout << "Folder:" << name << endl;
        for (auto child : children)
        {
            child->show();
        }
    }
};

int main()
{

    File *file1 = new File("resume.pdf");
    File *file2 = new File("notes.txt");
    File *file3 = new File("photo.jpg");

    Folder *documents = new Folder("Documents");
    Folder *photos = new Folder("Photos");
    Folder *root = new Folder("Root");

    documents->add(file1);
    documents->add(file2);

    photos->add(file3);

    root->add(documents);
    root->add(photos);

    root->show();

    return 0;
}