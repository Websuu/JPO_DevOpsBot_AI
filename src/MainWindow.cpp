#include "MainWindow.h"
#include "OllamaClient.h"
#include "CommandExecutor.h"
#include "Logger.h"
#include <QMessageBox>
#include <QFontDatabase>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    this->setWindowTitle("DevOpsBot AI - Powered by Local Ollama");
    this->resize(800, 600);

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);

    QFont codeFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);

    // 1. System Prompt / Context (Locked instruction mechanism)
    QLabel* contextLabel = new QLabel("<b>System Context</b> (Forces AI to return ONLY terminal commands):", this);
    contextField = new QTextEdit(this);
    contextField->setFixedHeight(70);
    contextField->setPlainText("You are a strict DevOps terminal assistant. Provide ONLY the raw Windows/Linux command to fulfill the request. No explanations. No markdown formatting. Just the command.");
    
    // 2. User Input
    QLabel* inputLabel = new QLabel("<b>User Input</b> (Natural Language):", this);
    inputField = new QLineEdit(this);
    inputField->setPlaceholderText("e.g. List all files larger than 100MB in C:/ or Check if network is up");
    inputField->setFixedHeight(35);

    // Execution Trigger
    executeBtn = new QPushButton("Generate && Execute Locally", this);
    executeBtn->setFixedHeight(40);
    
    // 3. AI Response
    QLabel* responseLabel = new QLabel("<b>AI Response</b> (Interpreted Command):", this);
    responseField = new QLineEdit(this);
    responseField->setReadOnly(true);
    responseField->setFont(codeFont);
    responseField->setStyleSheet("background-color: #f4f4f4; border: 1px solid #ccc;");

    // 4. Outputs
    QLabel* outputLabel = new QLabel("<b>Execution Output:</b>", this);
    outputField = new QTextEdit(this);
    outputField->setReadOnly(true);
    outputField->setFont(codeFont);
    outputField->setStyleSheet("background-color: #1e1e1e; color: #d4d4d4;");

    layout->addWidget(contextLabel);
    layout->addWidget(contextField);
    layout->addSpacing(10);
    layout->addWidget(inputLabel);
    layout->addWidget(inputField);
    layout->addSpacing(10);
    layout->addWidget(executeBtn);
    layout->addSpacing(10);
    layout->addWidget(responseLabel);
    layout->addWidget(responseField);
    layout->addSpacing(10);
    layout->addWidget(outputLabel);
    layout->addWidget(outputField);

    setCentralWidget(centralWidget);

    // Connect trigger
    connect(executeBtn, &QPushButton::clicked, this, &MainWindow::onExecuteClicked);
    connect(inputField, &QLineEdit::returnPressed, this, &MainWindow::onExecuteClicked);
}

void MainWindow::onExecuteClicked() {
    QString userPrompt = inputField->text().trimmed();
    QString systemContext = contextField->toPlainText().trimmed();

    if (userPrompt.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a natural language request.");
        return;
    }

    // Lock UI state during execution
    executeBtn->setEnabled(false);
    inputField->setEnabled(false);
    responseField->clear();
    outputField->setText("Interacting with localhost:11434... (Ensure Ollama is running)");

    // Instantiation of WorkerThread for asynchronous operation
    WorkerThread* worker = new WorkerThread(systemContext, userPrompt, this);
    
    connect(worker, &WorkerThread::commandGenerated, this, &MainWindow::onCommandGenerated);
    connect(worker, &WorkerThread::commandExecuted, this, &MainWindow::onCommandExecuted);
    connect(worker, &WorkerThread::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(worker, &WorkerThread::finished, worker, &QObject::deleteLater);

    worker->start();
}

void MainWindow::onCommandGenerated(const QString& command) {
    responseField->setText(command);
    outputField->setText("Command acquired. Executing locally...\n> " + command);
}

void MainWindow::onCommandExecuted(const QString& output) {
    outputField->append("\n" + output);
    executeBtn->setEnabled(true);
    inputField->setEnabled(true);
    inputField->setFocus();
}

void MainWindow::onErrorOccurred(const QString& errorMsg) {
    outputField->append("\n=== EXCEPTION CAUGHT ===\n" + errorMsg);
    executeBtn->setEnabled(true);
    inputField->setEnabled(true);
}

// ---------------- Worker Thread Implementation ----------------

WorkerThread::WorkerThread(const QString& context, const QString& prompt, QObject* parent) 
    : QThread(parent), m_context(context), m_prompt(prompt) {}

void WorkerThread::run() {
    try {
        Logger::info("WorkerThread started. Connecting to Ollama Client.");
        OllamaClient ollama;
        
        // Blocking API Call executed on the background thread
        std::string cmd = ollama.generateCommand(m_context.toStdString(), m_prompt.toStdString());
        
        // Propagate result dynamically
        emit commandGenerated(QString::fromStdString(cmd));

        // Exception-safe execution
        std::string result = CommandExecutor::execute(cmd);
        
        emit commandExecuted(QString::fromStdString(result));
        
    } catch (const OllamaConnectionException& e) {
        Logger::error(std::string("Ollama Connection Exception: ") + e.what());
        emit errorOccurred(QString::fromStdString(e.what()));
    } catch (const CommandExecutionException& e) {
        Logger::error(std::string("Command Execution Exception: ") + e.what());
        emit errorOccurred(QString::fromStdString(e.what()));
    } catch (const std::exception& e) {
        Logger::error(std::string("Standard Exception: ") + e.what());
        emit errorOccurred(QString::fromStdString(e.what()));
    } catch (...) {
        Logger::error("Unknown System Fault Occurred.");
        emit errorOccurred("Unknown System Fault.");
    }
}
