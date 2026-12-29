#ifndef DOCXREADER_H
#define DOCXREADER_H

#pragma once

#include <QString>

class DocxReader {
public:
    static bool extractText(const QString &filePath, QString &outText, QString *errorOut = nullptr);
};

#endif // DOCXREADER_H
