import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: root
    width: 1180
    height: 760
    visible: true
    title: "ResumeTailor — Qt 6 / Gemini"

    FileDialog {
        id: openDocxDialog
        fileMode: FileDialog.OpenFile
        nameFilters: ["Word documents (*.docx)"]
        onAccepted: {
            var text = resumeCtrl.importDocx(selectedFile.toString())
            if (text.length > 0) {
                resumeArea.text = text
            }
        }
    }

    FileDialog {
        id: savePdfDialog
        fileMode: FileDialog.SaveFile
        nameFilters: ["PDF files (*.pdf)"]
        onAccepted: resumeCtrl.exportPdf(selectedFile.toString(), resumeArea.text)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 14
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "ResumeTailor"
                font.pixelSize: 20
                font.bold: true
            }

            Item { Layout.fillWidth: true }

            BusyIndicator {
                running: resumeCtrl.busy
                visible: resumeCtrl.busy
                Layout.preferredWidth: 24
                Layout.preferredHeight: 24
            }

            Button {
                text: "Import .docx"
                enabled: !resumeCtrl.busy
                onClicked: openDocxDialog.open()
            }

            Button {
                text: resumeCtrl.busy ? "Analyzing..." : "Analyze with Gemini"
                enabled: !resumeCtrl.busy
                highlighted: true
                onClicked: resumeCtrl.analyze(resumeArea.text, jdArea.text, goalField.text)
            }

            Button {
                text: "Export Tailored PDF"
                enabled: !resumeCtrl.busy && resumeArea.text.length > 0
                onClicked: savePdfDialog.open()
            }
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Horizontal

            // Left: Inputs (Vertical SplitView + pinned goal bar)
            ColumnLayout {
                SplitView.preferredWidth: 520
                SplitView.minimumWidth: 360
                spacing: 8

                SplitView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    orientation: Qt.Vertical

                    // Top: Base Resume
                    ColumnLayout {
                        SplitView.fillWidth: true
                        SplitView.preferredHeight: parent.height * 0.55
                        SplitView.minimumHeight: 160
                        spacing: 4

                        Label {
                            text: "Base Resume (Imported from .docx or pasted)"
                            font.bold: true
                        }

                        ScrollView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true

                            TextArea {
                                id: resumeArea
                                width: parent.width
                                wrapMode: TextEdit.Wrap
                                placeholderText: "Click 'Import .docx' above or paste your resume here..."
                            }
                        }
                    }

                    // Bottom: Job Description
                    ColumnLayout {
                        SplitView.fillWidth: true
                        SplitView.preferredHeight: parent.height * 0.45
                        SplitView.minimumHeight: 140
                        spacing: 4

                        Label {
                            text: "Job Description"
                            font.bold: true
                        }

                        ScrollView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true

                            TextArea {
                                id: jdArea
                                width: parent.width
                                wrapMode: TextEdit.Wrap
                                placeholderText: "Paste the target Job Description here..."
                            }
                        }
                    }
                }

                // Pinned at the bottom: never shrinks
                Label {
                    text: "What do you need? (optional)"
                    font.bold: true
                    Layout.fillWidth: true
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 40
                    Layout.minimumHeight: 40
                    spacing: 8

                    TextField {
                        id: goalField
                        Layout.fillWidth: true
                        placeholderText: "e.g. Highlight C++/Qt leadership, shorten bullets, match ATS keywords..."
                        enabled: !resumeCtrl.busy
                        onAccepted: {
                            if (resumeArea.text.length > 0 && jdArea.text.length > 0) {
                                resumeCtrl.analyze(resumeArea.text, jdArea.text, goalField.text)
                            }
                        }
                    }

                    Button {
                        text: resumeCtrl.busy ? "Working..." : "Apply Request"
                        highlighted: true
                        enabled: !resumeCtrl.busy && resumeArea.text.length > 0 && jdArea.text.length > 0
                        onClicked: resumeCtrl.analyze(resumeArea.text, jdArea.text, goalField.text)
                    }
                }
            }

            // Right: Keywords & Interactive Diff
            ColumnLayout {
                SplitView.fillWidth: true
                SplitView.minimumWidth: 360
                spacing: 8

                Label {
                    text: "Matched Keywords: " + (resumeCtrl.matchedKeywords.length ? resumeCtrl.matchedKeywords.join(", ") : "—")
                    wrapMode: Text.Wrap
                    color: "#1b5e20"
                    Layout.fillWidth: true
                }

                Label {
                    text: "Missing Keywords: " + (resumeCtrl.missingKeywords.length ? resumeCtrl.missingKeywords.join(", ") : "—")
                    wrapMode: Text.Wrap
                    color: "#b71c1c"
                    Layout.fillWidth: true
                }

                Label { text: "Suggested Edits (uncheck any you want to skip):"; font.bold: true }

                ListView {
                    id: editsList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 8
                    model: resumeCtrl.editsModel

                    delegate: Frame {
                        width: editsList.width
                        ColumnLayout {
                            width: parent.width
                            spacing: 4

                            CheckBox {
                                text: model.section + " — " + model.reason
                                checked: model.accepted
                                font.bold: true
                                onToggled: model.accepted = checked
                                Layout.fillWidth: true
                            }

                            Label {
                                text: "− " + model.original
                                color: "#a31515"
                                wrapMode: Text.Wrap
                                Layout.fillWidth: true
                            }

                            Label {
                                text: "+ " + model.suggested
                                color: "#0b6b2b"
                                wrapMode: Text.Wrap
                                Layout.fillWidth: true
                            }
                        }
                    }
                }
            }
        }

        Label {
            Layout.fillWidth: true
            text: resumeCtrl.statusMessage
            color: "#444"
            font.pixelSize: 12
        }
    }
}