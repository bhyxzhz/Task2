#include <iostream>
#include <vector>
#include <string>
#include <sstream>

class TextJustifier {
public:
    static std::vector<std::string> fullJustify(const std::vector<std::string>& words, int maxWidth) {
        std::vector<std::string> result;

        if (words.empty()) {
            return result;
        }

        std::vector<std::string> currentLine;
        int currentLength = 0;

        for (const auto& word : words) {
            int spaceCount = currentLine.empty() ? 0 : 1;
            int potentialLength = currentLength + spaceCount + static_cast<int>(word.length());

            if (potentialLength <= maxWidth) {
                currentLine.push_back(word);
                currentLength = potentialLength;
            }
            else {
                if (!currentLine.empty()) {
                    result.push_back(justifyLine(currentLine, currentLength, maxWidth, false));
                }
                currentLine = { word };
                currentLength = word.length();
            }
        }

        if (!currentLine.empty()) {
            result.push_back(justifyLine(currentLine, currentLength, maxWidth, true));
        }

        return result;
    }

private:
    static std::string justifyLine(const std::vector<std::string>& lineWords,
        int currentLength, int maxWidth, bool isLastLine) {
        if (isLastLine || lineWords.size() == 1) {
            return leftJustify(lineWords, maxWidth);
        }
        else {
            return fullJustifyLine(lineWords, currentLength, maxWidth);
        }
    }

    static std::string leftJustify(const std::vector<std::string>& lineWords, int maxWidth) {
        std::string line;
        for (size_t i = 0; i < lineWords.size(); ++i) {
            line += lineWords[i];
            if (i < lineWords.size() - 1) {
                line += " ";
            }
        }
        while (line.length() < static_cast<size_t>(maxWidth)) {
            line += " ";
        }
        return line;
    }

    static std::string fullJustifyLine(const std::vector<std::string>& lineWords,
        int currentLength, int maxWidth) {
        int totalLetters = 0;
        for (const auto& word : lineWords) {
            totalLetters += static_cast<int>(word.length());
        }

        int totalSpaces = maxWidth - totalLetters;
        int gapCount = static_cast<int>(lineWords.size()) - 1;

        int baseSpaces = totalSpaces / gapCount;
        int extraSpaces = totalSpaces % gapCount;

        std::string line;
        for (int i = 0; i < static_cast<int>(lineWords.size()); ++i) {
            line += lineWords[i];
            if (i < static_cast<int>(lineWords.size()) - 1) {
                for (int j = 0; j < baseSpaces; ++j) {
                    line += " ";
                }
                if (i < extraSpaces) {
                    line += " ";
                }
            }
        }
        return line;
    }
};

// 解析单词输入
std::vector<std::string> parseWords(const std::string& input) {
    std::vector<std::string> words;
    std::stringstream ss(input);
    std::string word;

    std::cout << "输入的单词: " << input << std::endl;

    // 简单按空格分割
    while (ss >> word) {
        // 清理单词（移除可能的引号和逗号）
        if (!word.empty()) {
            // 移除开头和结尾的引号
            if (word.front() == '"' || word.front() == '\'') {
                word = word.substr(1);
            }
            if (word.back() == '"' || word.back() == '\'' || word.back() == ',') {
                word = word.substr(0, word.length() - 1);
            }
            words.push_back(word);
        }
    }

    return words;
}

void printResult(const std::vector<std::string>& result) {
    std::cout << "\n=== 文本对齐结果 ===" << std::endl;
    std::cout << "[" << std::endl;
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "    \"" << result[i] << "\"";
        if (i < result.size() - 1) {
            std::cout << ",";
        }
        std::cout << std::endl;
    }
    std::cout << "]" << std::endl;
}

int main() {
    std::cout << "=== 文本对齐程序 ===" << std::endl;
    std::cout << "可以直接输入宽度和单词，程序会实时计算对齐结果" << std::endl;
    std::cout << "输入 'quit' 退出程序\n" << std::endl;

    while (true) {
        // 输入最大宽度
        std::cout << "请输入最大宽度: ";
        std::string widthInput;
        std::getline(std::cin, widthInput);

        if (widthInput == "quit") {
            break;
        }

        int maxWidth;
        try {
            maxWidth = std::stoi(widthInput);
            if (maxWidth <= 0) {
                std::cout << "错误：宽度必须是正整数！" << std::endl;
                continue;
            }
        }
        catch (...) {
            std::cout << "错误：请输入有效的数字！" << std::endl;
            continue;
        }

        // 输入单词
        std::cout << "请输入单词（用空格分隔）: ";
        std::string wordsInput;
        std::getline(std::cin, wordsInput);

        if (wordsInput == "quit") {
            break;
        }

        if (wordsInput.empty()) {
            std::cout << "错误：单词不能为空！" << std::endl;
            continue;
        }

        // 解析单词
        std::vector<std::string> words = parseWords(wordsInput);

        if (words.empty()) {
            std::cout << "错误：没有找到有效的单词！" << std::endl;
            continue;
        }

        // 验证单词长度
        bool valid = true;
        for (const auto& word : words) {
            if (word.empty()) {
                std::cout << "错误：发现空单词！" << std::endl;
                valid = false;
                break;
            }
            if (static_cast<int>(word.length()) > maxWidth) {
                std::cout << "错误：单词 '" << word << "' 长度超过最大宽度！" << std::endl;
                valid = false;
                break;
            }
        }

        if (!valid) {
            continue;
        }

        // 执行文本对齐
        std::vector<std::string> result = TextJustifier::fullJustify(words, maxWidth);

        // 输出结果
        printResult(result);

        std::cout << "\n" << std::string(50, '=') << "\n" << std::endl;
    }

    std::cout << "程序已退出，谢谢使用！" << std::endl;
    return 0;
}