#include "plaintextedit.h"

PlainTextEdit::PlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
    setPlaceholderText("Enter Team");
}

void PlainTextEdit::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Escape) {
        clearFocus();
    } else {
        QPlainTextEdit::keyPressEvent(event);
    }
}
