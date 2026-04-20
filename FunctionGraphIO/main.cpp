#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

ostream& hr(ostream& os) {
    os << "\n" << string(78, '=') << "\n";
    return os;
}

ostream& softsep(ostream& os) {
    os << string(78, '-') << "\n";
    return os;
}

class FunctionData {
private:
    double* x;
    double* y;
    size_t n;
    int yColumn;
    string name;

    void release() {
        delete[] x;
        delete[] y;
        x = nullptr;
        y = nullptr;
        n = 0;
    }

public:
    FunctionData(const string& functionName = "f", int column = 2)
        : x(nullptr), y(nullptr), n(0), yColumn(column), name(functionName) {}

    FunctionData(const FunctionData& other)
        : x(nullptr), y(nullptr), n(other.n), yColumn(other.yColumn), name(other.name) {
        if (n > 0) {
            x = new double[n];
            y = new double[n];
            for (size_t i = 0; i < n; ++i) {
                x[i] = other.x[i];
                y[i] = other.y[i];
            }
        }
    }

    FunctionData& operator=(const FunctionData& other) {
        if (this != &other) {
            release();
            n = other.n;
            yColumn = other.yColumn;
            name = other.name;
            if (n > 0) {
                x = new double[n];
                y = new double[n];
                for (size_t i = 0; i < n; ++i) {
                    x[i] = other.x[i];
                    y[i] = other.y[i];
                }
            }
        }
        return *this;
    }

    ~FunctionData() {
        release();
    }

    friend istream& operator>>(istream& in, FunctionData& f);
    friend ostream& operator<<(ostream& out, const FunctionData& f);
    friend void printExtrema(const FunctionData& f1, const FunctionData& f2);
};

istream& operator>>(istream& in, FunctionData& f) {
    vector<double> xv;
    vector<double> yv;
    double a, b, c;

    while (in >> a >> b >> c) {
        xv.push_back(a);
        yv.push_back(f.yColumn == 2 ? b : c);
    }

    if (xv.empty()) {
        in.setstate(ios::failbit);
        return in;
    }

    f.release();
    f.n = xv.size();
    f.x = new double[f.n];
    f.y = new double[f.n];
    for (size_t i = 0; i < f.n; ++i) {
        f.x[i] = xv[i];
        f.y[i] = yv[i];
    }
    return in;
}

ostream& operator<<(ostream& out, const FunctionData& f) {
    out << hr;
    out << "Function: " << f.name << "\n";
    out << softsep;
    out << left << setw(12) << "x" << setw(12) << "y" << "\n";
    out << softsep;
    out << fixed << setprecision(3);
    for (size_t i = 0; i < f.n; ++i) {
        out << setw(12) << f.x[i] << setw(12) << f.y[i] << "\n";
    }
    out << softsep;

    const int width = 61;
    const int height = 21;
    vector<string> grid(height, string(width, ' '));

    double minX = f.x[0], maxX = f.x[0], minY = f.y[0], maxY = f.y[0];
    for (size_t i = 1; i < f.n; ++i) {
        minX = min(minX, f.x[i]);
        maxX = max(maxX, f.x[i]);
        minY = min(minY, f.y[i]);
        maxY = max(maxY, f.y[i]);
    }

    if (fabs(maxX - minX) < 1e-9) maxX = minX + 1.0;
    if (fabs(maxY - minY) < 1e-9) maxY = minY + 1.0;

    int xAxisRow = -1;
    int yAxisCol = -1;
    if (minY <= 0.0 && maxY >= 0.0)
        xAxisRow = static_cast<int>(round((maxY - 0.0) / (maxY - minY) * (height - 1)));
    if (minX <= 0.0 && maxX >= 0.0)
        yAxisCol = static_cast<int>(round((0.0 - minX) / (maxX - minX) * (width - 1)));

    if (xAxisRow >= 0 && xAxisRow < height)
        for (int c = 0; c < width; ++c) grid[xAxisRow][c] = '-';
    if (yAxisCol >= 0 && yAxisCol < width)
        for (int r = 0; r < height; ++r) grid[r][yAxisCol] = '|';
    if (xAxisRow >= 0 && yAxisCol >= 0 && xAxisRow < height && yAxisCol < width)
        grid[xAxisRow][yAxisCol] = '+';

    auto minIt = min_element(f.y, f.y + f.n);
    auto maxIt = max_element(f.y, f.y + f.n);
    size_t minIndex = static_cast<size_t>(distance(f.y, minIt));
    size_t maxIndex = static_cast<size_t>(distance(f.y, maxIt));

    for (size_t i = 0; i < f.n; ++i) {
        int col = static_cast<int>(round((f.x[i] - minX) / (maxX - minX) * (width - 1)));
        int row = static_cast<int>(round((maxY - f.y[i]) / (maxY - minY) * (height - 1)));
        char ch = '*';
        if (i == minIndex) ch = 'm';
        if (i == maxIndex) ch = 'M';
        if (row >= 0 && row < height && col >= 0 && col < width) grid[row][col] = ch;
    }

    out << "ASCII graph (M=max, m=min):\n";
    for (const auto& row : grid) out << row << '\n';
    out << "X range: [" << minX << "; " << maxX << "]  Y range: [" << minY << "; " << maxY << "]\n";
    out << hr;
    return out;
}

void printExtrema(const FunctionData& f1, const FunctionData& f2) {
    double globalMin = f1.y[0], globalMax = f1.y[0];
    string minName = f1.name, maxName = f1.name;
    double minX = f1.x[0], maxX = f1.x[0];

    auto process = [&](const FunctionData& f) {
        for (size_t i = 0; i < f.n; ++i) {
            if (f.y[i] < globalMin) {
                globalMin = f.y[i];
                minName = f.name;
                minX = f.x[i];
            }
            if (f.y[i] > globalMax) {
                globalMax = f.y[i];
                maxName = f.name;
                maxX = f.x[i];
            }
        }
    };

    process(f1);
    process(f2);

    cout << hr;
    cout << "Global extrema from source file\n";
    cout << softsep;
    cout << "Minimum value: " << globalMin << " in " << minName << " at x = " << minX << "\n";
    cout << "Maximum value: " << globalMax << " in " << maxName << " at x = " << maxX << "\n";
    cout << hr;
}

void formatFile(const fs::path& inputFile, const fs::path& outputFile) {
    ifstream in(inputFile);
    if (!in) throw runtime_error("Cannot open input data file.");

    ofstream out(outputFile);
    if (!out) throw runtime_error("Cannot open output data file.");

    double a, b, c;
    out << fixed << setprecision(3) << showpos;
    while (in >> a >> b >> c) {
        out << setw(10) << a << '\t'
            << setw(10) << b << '\t'
            << setw(10) << c << '\n';
    }
}

fs::path findSourceFile(const string& fileName) {
    vector<fs::path> candidates = {
        fs::current_path() / fileName,
        fs::current_path() / "FunctionGraphIO" / fileName,
        fs::current_path().parent_path() / fileName,
        fs::current_path().parent_path() / "FunctionGraphIO" / fileName,
        fs::current_path().parent_path().parent_path() / "FunctionGraphIO" / fileName,
        fs::current_path().parent_path().parent_path().parent_path() / "FunctionGraphIO" / fileName
    };

    for (const auto& p : candidates) {
        if (!p.empty() && fs::exists(p)) return fs::absolute(p);
    }
    return {};
}

int main() {
    try {
        const string sourceName = "functions_data.txt";
        const string formattedName = "functions_data_formatted.txt";

        fs::path source = findSourceFile(sourceName);
        if (source.empty()) {
            throw runtime_error(
                "Source file not found. Place functions_data.txt near the EXE or keep it in the project folder FunctionGraphIO.");
        }

        fs::path formatted = fs::current_path() / formattedName;

        FunctionData f1("y1 = x^2", 2);
        FunctionData f2("y2 = 2x + 1", 3);

        ifstream in1(source);
        if (!in1) throw runtime_error("Cannot open source file.");
        in1 >> f1;
        in1.close();

        ifstream in2(source);
        if (!in2) throw runtime_error("Cannot open source file.");
        in2 >> f2;
        in2.close();

        cout << "Source file: " << source.string() << "\n";
        cout << "Demonstration of custom extraction, insertion and manipulators\n";
        cout << f1;
        cout << f2;

        printExtrema(f1, f2);

        formatFile(source, formatted);
        cout << "Formatted file created: " << formatted.string() << "\n";
    }
    catch (const exception& ex) {
        cerr << "Error: " << ex.what() << endl;
        return 1;
    }

    return 0;
}
