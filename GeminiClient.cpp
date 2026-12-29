#include "GeminiClient.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QUrl>

GeminiClient::GeminiClient(QObject *parent) : QObject(parent) {}

void GeminiClient::analyze(const QString &apiKey, const QString &resumeText, const QString &jobDescription, const QString &userGoal) {
    const QString model = "gemini-3.8-flash";
    const QUrl url(QString("https://generativelanguage.googleapis.com/v1beta/models/%1:generateContent?key=%2")
                       .arg(model, apiKey));

    const QString effectiveGoal = userGoal.trimmed().isEmpty()
                                      ? "Identify keyword gaps and suggest concise edits that improve alignment with the JD."
                                      : userGoal.trimmed();

    const QString systemPrompt =
        "You are an expert ATS resume tailoring assistant. Compare the RESUME against the JOB DESCRIPTION. "
        "Do NOT invent skills or experience the candidate does not have. "
        "Return ONLY valid JSON with this exact schema:\n"
        "{\n"
        "  \"matched_keywords\": [\"...\"],\n"
        "  \"missing_keywords\": [\"...\"],\n"
        "  \"edits\": [\n"
        "    {\n"
        "      \"section\": \"Summary or Experience\",\n"
        "      \"original\": \"exact snippet from resume\",\n"
        "      \"suggested\": \"improved tailored snippet\",\n"
        "      \"reason\": \"short explanation\"\n"
        "    }\n"
        "  ]\n"
        "}";

    const QString userPrompt = QString("RESUME:\n%1\n\nJOB DESCRIPTION:\n%2")
                                   .arg(resumeText, jobDescription);

    QJsonObject body;
    body["systemInstruction"] = QJsonObject{
        {"parts", QJsonArray{QJsonObject{{"text", systemPrompt}}}}
    };
    body["contents"] = QJsonArray{
        QJsonObject{
            {"role", "user"},
            {"parts", QJsonArray{QJsonObject{{"text", userPrompt}}}}
        }
    };
    body["generationConfig"] = QJsonObject{
        {"temperature", 0.2},
        {"responseMimeType", "application/json"}
    };

    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = m_nam.post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit analysisFailed(QString("Network/API error: %1\n%2")
                                    .arg(reply->errorString(), QString::fromUtf8(reply->readAll())));
            return;
        }

        const QJsonDocument outerDoc = QJsonDocument::fromJson(reply->readAll());
        const QString text = outerDoc["candidates"][0]["content"]["parts"][0]["text"].toString();
        if (text.isEmpty()) {
            emit analysisFailed("Empty response from Gemini API.");
            return;
        }

        QJsonParseError err;
        const QJsonDocument innerDoc = QJsonDocument::fromJson(text.toUtf8(), &err);
        if (err.error != QJsonParseError::NoError || !innerDoc.isObject()) {
            emit analysisFailed("Failed to parse JSON from Gemini: " + err.errorString());
            return;
        }

        emit analysisSucceeded(innerDoc.object());
    });
}
