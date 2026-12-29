#ifndef GEMINICLIENT_H
#define GEMINICLIENT_H

#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>

class GeminiClient : public QObject {
    Q_OBJECT
public:
    explicit GeminiClient(QObject *parent = nullptr);
    void analyze(const QString &apiKey, const QString &resumeText, const QString &jobDescription, const QString &userGoal = {});

signals:
    void analysisSucceeded(const QJsonObject &result);
    void analysisFailed(const QString &errorMessage);

private:
    QNetworkAccessManager m_nam;
};

#endif // GEMINICLIENT_H
