#include <jni.h>
#include <string>
#include <sstream>
#include <vector>
#include <regex>

// Convert jstring to std::string
std::string jstringToStdString(JNIEnv* env, jstring jStr) {
    const char* chars = env->GetStringUTFChars(jStr, nullptr);
    std::string str(chars);
    env->ReleaseStringUTFChars(jStr, chars);
    return str;
}

// Parse matrix string like "1,2;3,4" or "1,2\n3,4"
std::vector<std::vector<int>> parseMatrix(const std::string& input) {
    std::vector<std::vector<int>> matrix;
    std::stringstream ss(input);
    std::string row;

    // Replace ; with \n to handle both formats
    std::string formattedInput = std::regex_replace(input, std::regex(";"), "\n");
    std::stringstream inputStream(formattedInput);

    while (std::getline(inputStream, row)) {
        std::stringstream rowStream(row);
        std::string cell;
        std::vector<int> rowVec;

        while (std::getline(rowStream, cell, ',')) {
            try {
                rowVec.push_back(std::stoi(cell));
            } catch (...) {
                rowVec.push_back(0);  // fallback
            }
        }

        if (!rowVec.empty()) {
            matrix.push_back(rowVec);
        }
    }

    return matrix;
}

// Format 2D vector to readable string
std::string formatMatrix(const std::vector<std::vector<int>>& matrix) {
    std::ostringstream out;
    for (const auto& row : matrix) {
        for (int val : row) {
            out << val << "\t";  // tab for better spacing
        }
        out << "\n";
    }
    return out.str();
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_matrix_1calculator_MainActivity_calculateMatrix(
        JNIEnv* env, jobject,
        jstring op, jstring mat1, jstring mat2) {

    std::string opStr = jstringToStdString(env, op);
    std::string mat1Str = jstringToStdString(env, mat1);
    std::string mat2Str = jstringToStdString(env, mat2);

    auto A = parseMatrix(mat1Str);
    auto B = parseMatrix(mat2Str);

    int rows = A.size();
    int cols = A[0].size();

    std::vector<std::vector<int>> result;

    if (opStr == "add") {
        result.resize(rows, std::vector<int>(cols, 0));
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result[i][j] = A[i][j] + B[i][j];

    } else if (opStr == "sub") {
        result.resize(rows, std::vector<int>(cols, 0));
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result[i][j] = A[i][j] - B[i][j];

    } else if (opStr == "mul") {
        int aRows = A.size();
        int aCols = A[0].size();
        int bCols = B[0].size();

        result.assign(aRows, std::vector<int>(bCols, 0));
        for (int i = 0; i < aRows; ++i)
            for (int j = 0; j < bCols; ++j)
                for (int k = 0; k < aCols; ++k)
                    result[i][j] += A[i][k] * B[k][j];

    } else {
        return env->NewStringUTF("Invalid operation.");
    }

    std::string resultStr = formatMatrix(result);
    return env->NewStringUTF(resultStr.c_str());
}
