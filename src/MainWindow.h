#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QThread>

class WorkerThread;

/// @brief Main GUI window for DevOpsBot AI.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onExecuteClicked();
    void onCommandGenerated(const QString& command);
    void onCommandExecuted(const QString& output);
    void onErrorOccurred(const QString& errorMsg);

private:
    QLineEdit* inputField;
    QTextEdit* contextField;
    QLineEdit* responseField;
    QTextEdit* outputField;
    QPushButton* executeBtn;
    
    void setupUI();
};

/// @brief Worker thread for performing network and execution tasks asynchronously.
/// Ensures the GUI remains responsive.
class WorkerThread : public QThread {
    Q_OBJECT
public:
    WorkerThread(const QString& context, const QString& prompt, QObject* parent = nullptr);
    void run() override;

signals:
    void commandGenerated(const QString& command);
    void commandExecuted(const QString& output);
    void errorOccurred(const QString& errorMsg);

private:
    QString m_context;
    QString m_prompt;
};

#endif // MAINWINDOW_H
