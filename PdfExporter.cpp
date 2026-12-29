#include "PdfExporter.h"
#include <QTextDocument>
#include <QPrinter>
#include <QPageSize>
#include <QPageLayout>
#include <QMarginsF>
#include <QUrl>

bool PdfExporter::exportPlainTextToPdf(const QString &outputPath, const QString &resumeText, QString *errorOut) {
    QString cleanPath = outputPath;
    if (cleanPath.startsWith("file:///")) {
        cleanPath = QUrl(outputPath).toLocalFile();
    }
    if (!cleanPath.endsWith(".pdf", Qt::CaseInsensitive)) {
        cleanPath += ".pdf";
    }

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(cleanPath);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(14, 14, 14, 14), QPageLayout::Millimeter);

    QString html = "<div style='font-family: Segoe UI, Arial, sans-serif; font-size: 10pt; line-height: 1.45;'>";
    const QStringList lines = resumeText.split('\n');
    for (const QString &rawLine : lines) {
        const QString line = rawLine.toHtmlEscaped();
        if (line.trimmed().isEmpty()) {
            html += "<br/>";
        } else if (line.trimmed() == line.trimmed().toUpper() && line.trimmed().length() > 3) {
            html += QString("<h3 style='margin: 12px 0 4px 0; border-bottom: 1px solid #333; color: #111;'>%1</h3>").arg(line);
        } else {
            html += QString("<p style='margin: 2px 0;'>%1</p>").arg(line);
        }
    }
    html += "</div>";

    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);

    if (errorOut) *errorOut = QString();
    return true;
}
