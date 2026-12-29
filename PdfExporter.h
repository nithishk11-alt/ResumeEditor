#ifndef PDFEXPORTER_H
#define PDFEXPORTER_H

#pragma once

#include <QString>

class PdfExporter {
public:
    static bool exportPlainTextToPdf(const QString &outputPath, const QString &resumeText, QString *errorOut = nullptr);
};

#endif // PDFEXPORTER_H
