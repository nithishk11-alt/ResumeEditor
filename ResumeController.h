#ifndef RESUMECONTROLLER_H
#define RESUMECONTROLLER_H

#pragma once

#include <QObject>
#include <QStringList>
#include "GeminiClient.h"
#include "EditListModel.h"

class ResumeController : public QObject {
    Q_OBJECT
    Q_PROPERTY(EditListModel* editsModel READ editsModel CONSTANT)
    Q_PROPERTY(QStringList matchedKeywords READ matchedKeywords NOTIFY keywordsChanged)
    Q_PROPERTY(QStringList missingKeywords READ missingKeywords NOTIFY keywordsChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    explicit ResumeController(QObject *parent = nullptr);

    EditListModel* editsModel() { return &m_editsModel; }
    QStringList matchedKeywords() const { return m_matchedKeywords; }
    QStringList missingKeywords() const { return m_missingKeywords; }
    bool busy() const { return m_busy; }
    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE QString importDocx(const QString &fileUrl);
    Q_INVOKABLE void analyze(const QString &resumeText, const QString &jobDescription,const QString &userGoal = {});
    Q_INVOKABLE QString applyAcceptedEdits(const QString &baseResumeText) const;
    Q_INVOKABLE bool exportPdf(const QString &fileUrl, const QString &baseResumeText);

signals:
    void keywordsChanged();
    void busyChanged();
    void statusMessageChanged();

private:
    void setBusy(bool b);
    void setStatus(const QString &msg);

    GeminiClient m_gemini;
    EditListModel m_editsModel;
    QStringList m_matchedKeywords;
    QStringList m_missingKeywords;
    bool m_busy = false;
    QString m_statusMessage = "Ready. Import a .docx resume and set GEMINI_API_KEY env variable.";
};



#endif // RESUMECONTROLLER_H
