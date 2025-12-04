#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget w;
    w.resize(700, 400);
    w.setMinimumSize(300, 150);
    QVBoxLayout *layout = new QVBoxLayout(&w);
    QLabel *label = new QLabel;
    QPushButton *btn = new QPushButton("Нова цитата");
    QStringList lines;
    QFile file("quotes.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        in.setEncoding(QStringConverter::Utf8);
        while (!in.atEnd()) lines << in.readLine();
    }
    QObject::connect(btn, &QPushButton::clicked, [&]()
    {
        if (!lines.isEmpty())
        {
            int i = QRandomGenerator::global()->bounded(lines.size());
            label->setText(lines[i]);
        }
    });
    layout->addWidget(label);
    layout->addWidget(btn);
    w.setLayout(layout);
    w.setWindowTitle("Quotes");
    w.show();
    return app.exec();
}
