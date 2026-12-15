#include <cerrno>
#include <fstream>
#include <iostream>
#include <string>

static bool readFile(std::ifstream& input, std::string& content) {
    char buffer[8192];
    while (input) {
        // Some file buffers signal EOF on a directory read and set errno.
        errno = 0;
        input.read(buffer, sizeof(buffer));
        if (input.bad() || (input.fail() && (!input.eof() || errno != 0)))
            return false;
        content.append(buffer, input.gcount());
    }
    return true;
}

static void replaceAll(std::ostream& output, const std::string& content,
                       const std::string& from, const std::string& to) {
    std::string::size_type start = 0;
    std::string::size_type match;
    while ((match = content.find(from, start)) != std::string::npos) {
        output.write(content.data() + start, match - start);
        output << to;
        start = match + from.size();
    }
    if (start < content.size())
        output.write(content.data() + start, content.size() - start);
}

static int error(const std::string& message) {
    std::cout << "Error: " << message << std::endl;
    return 1;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
        return 1;
    }
    const std::string filename = argv[1];
    const std::string from = argv[2];
    if (from.empty())
        return error("s1 cannot be empty");

    std::ifstream input(filename.c_str(), std::ios::binary);
    if (!input)
        return error("Could not open file " + filename);
    std::string content;
    if (!readFile(input, content))
        return error("Could not read file " + filename);

    const std::string destination = filename + ".replace";
    std::ofstream output(destination.c_str(), std::ios::binary);
    if (!output)
        return error("Could not create output file " + destination);
    replaceAll(output, content, from, argv[3]);
    output.close();
    if (!output)
        return error("Could not write output file " + destination);
    std::cout << "File processed successfully. Output: " << destination << std::endl;
    return 0;
}
