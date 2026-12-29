#include "ResumeController.h"
#include "DocxReader.h"
#include "PdfExporter.h"
#include <QProcessEnvironment>
#include <QJsonArray>

ResumeController::ResumeController(QObject *parent) : QObject(parent) {
    connect(&m_gemini, &GeminiClient::analysisSucceeded, this, [this](const QJsonObject &res) {
        m_matchedKeywords.clear();
        for (const auto &v : res["matched_keywords"].toArray())
            m_matchedKeywords.append(v.toString());

        m_missingKeywords.clear();
        for (const auto &v : res["missing_keywords"].toArray())
            m_missingKeywords.append(v.toString());

        m_editsModel.setEdits(res["edits"].toArray());
        emit keywordsChanged();
        setBusy(false);
        setStatus(QString("Done! %1 suggested edits loaded.").arg(m_editsModel.rowCount()));
    });

    connect(&m_gemini, &GeminiClient::analysisFailed, this, [this](const QString &err) {
        setBusy(false);
        setStatus("Error: " + err);
    });
}

QString ResumeController::importDocx(const QString &fileUrl) {
    QString text;
    QString err;
    if (!DocxReader::extractText(fileUrl, text, &err)) {
        setStatus("Import failed: " + err);
        return {};
    }
    setStatus("Imported .docx resume successfully.");
    return text;
}

void ResumeController::analyze(const QString &resumeText, const QString &jobDescription, const QString &userGoal) {
    const QString apiKey = QProcessEnvironment::systemEnvironment().value("GEMINI_API_KEY").trimmed();
    if (apiKey.isEmpty()) {
        setStatus("Error: GEMINI_API_KEY environment variable is not set.");
        return;
    }
    if (resumeText.trimmed().isEmpty() || jobDescription.trimmed().isEmpty()) {
        setStatus("Please import/paste your resume text and the job description.");
        return;
    }

    setBusy(true);
    setStatus("Calling Gemini API...");
    m_editsModel.clear();
    m_gemini.analyze(apiKey, resumeText, jobDescription, userGoal);
}

QString ResumeController::applyAcceptedEdits(const QString &baseResumeText) const {
    QString updated = baseResumeText;
    const auto accepted = m_editsModel.acceptedEdits();
    for (const auto &e : accepted) {
        if (!e.original.isEmpty() && updated.contains(e.original)) {
            updated.replace(e.original, e.suggested);
        }
    }
    return updated;
}

bool ResumeController::exportPdf(const QString &fileUrl, const QString &baseResumeText) {
    const QString finalText = applyAcceptedEdits(baseResumeText);
    QString err;
    const bool ok = PdfExporter::exportPlainTextToPdf(fileUrl, finalText, &err);
    setStatus(ok ? "PDF exported successfully!" : ("Export failed: " + err));
    return ok;
}

void ResumeController::setBusy(bool b) {
    if (m_busy == b) return;
    m_busy = b;
    emit busyChanged();
}

void ResumeController::setStatus(const QString &msg) {
    if (m_statusMessage == msg) return;
    m_statusMessage = msg;
    emit statusMessageChanged();
}
