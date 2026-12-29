#include "DocxReader.h"
#include <private/qzipreader_p.h>
#include <QXmlStreamReader>
#include <QFile>
#include <QUrl>

bool DocxReader::extractText(const QString &filePath, QString &outText, QString *errorOut) {
    QString cleanPath = filePath;
    if (cleanPath.startsWith("file:///")) {
        cleanPath = QUrl(filePath).toLocalFile();
    }

    QZipReader zip(cleanPath, QIODevice::ReadOnly);
    if (!zip.exists() || zip.status() != QZipReader::NoError) {
        if (errorOut) *errorOut = "Could not open .docx archive: " + cleanPath;
        return false;
    }

    const QByteArray xmlData = zip.fileData("word/document.xml");
    if (xmlData.isEmpty()) {
        if (errorOut) *errorOut = "Invalid .docx file (missing word/document.xml).";
        return false;
    }

    QXmlStreamReader xml(xmlData);
    QString result;
    QString currentParagraph;

    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isStartElement()) {
            const auto name = xml.name();
            if (name == u"t") {
                currentParagraph += xml.readElementText();
            } else if (name == u"tab") {
                currentParagraph += '\t';
            } else if (name == u"br") {
                currentParagraph += '\n';
            }
        } else if (xml.isEndElement() && xml.name() == u"p") {
            result += currentParagraph + '\n';
            currentParagraph.clear();
        }
    }

    if (xml.hasError()) {
        if (errorOut) *errorOut = "XML parse error: " + xml.errorString();
        return false;
    }

    outText = result.trimmed();
    return true;
}
