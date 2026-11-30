
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
#include <cctype>       // 추가: 소문자 변환
#include <limits>       // 추가: 입력 버퍼 처리
using namespace std;


// 추가: 문자열 전체 소문자 변환
string toLowerCase(string text) {
    for (char& c : text) {
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    return text;
}


// 기존: 문자열을 단어 단위로 분리
vector<string> tokenize(string text) {
    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}


// 기존: Document 클래스
class Document {
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    // 수정: 전처리 방식 선택 기능 추가
    void load(bool useLowerCase = false) {
        ifstream file(filename);

        if (!file)
            throw runtime_error(
                "파일을 열 수 없습니다: " + filename
            );

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        // 추가: 선택에 따라 소문자 변환
        if (useLowerCase)
            text = toLowerCase(text);

        words = tokenize(text);
        file.close();
    }
};


// 기존: 단어 위치 찾기
int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < static_cast<int>(vocabulary.size()); i++) {
        if (vocabulary[i] == word)
            return i;
    }

    return -1;
}


// 기존: 전체 단어 사전 생성
vector<string> buildVocabulary(
    const vector<Document>& documents
) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}


// 기존: Count Vector 생성
vector<double> makeTFVector(
    const vector<string>& words,
    const vector<string>& vocabulary
) {
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);

        if (index != -1)
            tf[index]++;
    }

    return tf;
}


// 추가 1: Binary Vector 생성
vector<double> makeBinaryVector(
    const vector<string>& words,
    const vector<string>& vocabulary
) {
    vector<double> binary = makeTFVector(words, vocabulary);

    for (double& value : binary) {
        if (value > 0)
            value = 1.0;
        else
            value = 0.0;
    }

    return binary;
}


// 추가 2: Smoothing TF Vector 생성
vector<double> makeSmoothingTFVector(
    const vector<string>& words,
    const vector<string>& vocabulary
) {
    vector<double> tf = makeTFVector(words, vocabulary);

    for (double& value : tf) {
        if (value > 0)
            value = 1.0 + log(value);
        else
            value = 0.0;
    }

    return tf;
}


// 추가 3: IDF Vector 생성
vector<double> makeIDFVector(
    const vector<Document>& documents,
    const vector<string>& vocabulary
) {
    vector<double> idf(vocabulary.size(), 0.0);

    double N = static_cast<double>(documents.size());

    for (int i = 0; i < static_cast<int>(vocabulary.size()); i++) {
        int df = 0;

        for (const Document& doc : documents) {
            if (findWord(doc.words, vocabulary[i]) != -1)
                df++;
        }

        if (df > 0)
            idf[i] = log(N / df);
    }

    return idf;
}


// 추가 4: TF-IDF Vector 생성
vector<double> makeTFIDFVector(
    const vector<string>& words,
    const vector<string>& vocabulary,
    const vector<double>& idf
) {
    vector<double> tf = makeTFVector(words, vocabulary);

    for (int i = 0; i < static_cast<int>(tf.size()); i++) {
        tf[i] = tf[i] * idf[i];
    }

    return tf;
}


// 추가 5: 사용자 선택에 따른 Vector 생성
vector<double> makeSelectedVector(
    const vector<string>& words,
    const vector<string>& vocabulary,
    const vector<double>& idf,
    int vectorType
) {
    switch (vectorType) {
    case 1:
        return makeTFVector(words, vocabulary);

    case 2:
        return makeBinaryVector(words, vocabulary);

    case 3:
        return makeSmoothingTFVector(words, vocabulary);

    case 4:
        return makeTFIDFVector(words, vocabulary, idf);

    default:
        throw runtime_error("잘못된 Vector 선택입니다.");
    }
}


// 기존: 코사인 유사도 계산
double cosineSimilarity(
    const vector<double>& a,
    const vector<double>& b
) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < static_cast<int>(a.size()); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}


// 기존: Vector 출력
void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}


int main() {
    try {
        // 추가: Vector 표현 방식 선택
        int vectorType;

        cout << "==============================" << endl;
        cout << " Information Retrieval System " << endl;
        cout << "==============================" << endl;

        cout << endl;
        cout << "Vector 표현 방식을 선택하세요." << endl;
        cout << "1. Count Vector" << endl;
        cout << "2. Binary Vector" << endl;
        cout << "3. Smoothing TF Vector" << endl;
        cout << "4. TF-IDF Vector" << endl;
        cout << "선택: ";

        if (!(cin >> vectorType) ||
            vectorType < 1 || vectorType > 4) {
            throw runtime_error(
                "Vector 표현 방식은 1~4번 중 선택해야 합니다."
            );
        }


        // 추가: 전처리 방식 선택
        int preprocessType;

        cout << endl;
        cout << "문자열 전처리 방식을 선택하세요." << endl;
        cout << "1. 원본 문자열 유지" << endl;
        cout << "2. 전체 소문자 변환" << endl;
        cout << "선택: ";

        if (!(cin >> preprocessType) ||
            preprocessType < 1 || preprocessType > 2) {
            throw runtime_error(
                "전처리 방식은 1~2번 중 선택해야 합니다."
            );
        }

        bool useLowerCase = (preprocessType == 2);

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );


        // 기존: Document 객체 생성
        vector<Document> documents;

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));


        // 수정: 선택한 전처리 방식 적용
        for (Document& doc : documents)
            doc.load(useLowerCase);


        // 기존: Vocabulary 생성
        vector<string> vocabulary =
            buildVocabulary(documents);


        // 추가: IDF Vector 생성
        vector<double> idf =
            makeIDFVector(documents, vocabulary);


        // 추가: 선택한 설정 출력
        string vectorNames[4] = {
            "Count Vector",
            "Binary Vector",
            "Smoothing TF Vector",
            "TF-IDF Vector"
        };

        cout << endl;
        cout << "선택한 Vector: "
             << vectorNames[vectorType - 1] << endl;

        cout << "전처리 방식: ";

        if (useLowerCase)
            cout << "전체 소문자 변환" << endl;
        else
            cout << "원본 문자열 유지" << endl;


        // 기존: Vocabulary 출력
        cout << endl;
        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";

        cout << "]" << endl;


        // 수정: 선택한 표현 방식으로 Vector 생성
        for (Document& doc : documents) {
            doc.tfVector = makeSelectedVector(
                doc.words,
                vocabulary,
                idf,
                vectorType
            );
        }


        // 문서별 Vector 출력
        cout << endl;
        cout << "Document "
             << vectorNames[vectorType - 1] << "s" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }


        // 기존: 검색어 입력
        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);


        // 추가: 검색어에도 동일한 전처리 적용
        if (useLowerCase)
            query = toLowerCase(query);

        vector<string> queryWords = tokenize(query);


        // 수정: 검색어에도 동일한 Vector 표현 적용
        vector<double> queryVector = makeSelectedVector(
            queryWords,
            vocabulary,
            idf,
            vectorType
        );

        cout << "Query "
             << vectorNames[vectorType - 1] << " ";

        printVector(queryVector);


        // 기존: 문서별 코사인 유사도 계산
        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(
                queryVector,
                doc.tfVector
            );

            cout << doc.filename << " : "
                 << doc.similarity << endl;
        }


        // 기존: 가장 유사한 문서 찾기
        int bestIndex = 0;

        for (int i = 1; i < static_cast<int>(documents.size()); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;

        // 추가: 모든 문서의 유사도가 0인 경우 처리
        if (documents[bestIndex].similarity == 0.0) {
            cout << "유사한 문서를 찾을 수 없습니다." << endl;
        }
        else {
            cout << "가장 유사한 문서: "
                 << documents[bestIndex].filename << endl;

            cout << "유사도: "
                 << documents[bestIndex].similarity << endl;
        }
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}
