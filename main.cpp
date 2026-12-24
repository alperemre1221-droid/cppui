#include <QtWidgets>
#include <QtSql>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("kutuphane.db");
    if (!db.open()) { QMessageBox::critical(nullptr, "Hata", db.lastError().text()); return 1; }
    QSqlQuery("CREATE TABLE IF NOT EXISTS kitap(id INTEGER PRIMARY KEY, ad TEXT, yazar TEXT, stok INTEGER)");

    QWidget w; w.setWindowTitle("Kütüphane"); w.resize(700, 450);
    auto *ad = new QLineEdit, *yazar = new QLineEdit;
    auto *stok = new QSpinBox; stok->setRange(0, 999);
    auto *tablo = new QTableWidget(0, 4);
    tablo->setHorizontalHeaderLabels({"No", "Kitap", "Yazar", "Stok"});
    tablo->setColumnHidden(0, true);
    tablo->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablo->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablo->setSelectionMode(QAbstractItemView::SingleSelection);
    tablo->setEditTriggers(QAbstractItemView::NoEditTriggers);
    auto *ekle = new QPushButton("Ekle"), *guncelle = new QPushButton("Güncelle"), *sil = new QPushButton("Sil");

    auto *form = new QFormLayout;
    form->addRow("Kitap adı", ad); form->addRow("Yazar", yazar); form->addRow("Stok", stok);
    auto *butonlar = new QHBoxLayout;
    for (auto *b : {ekle, guncelle, sil}) butonlar->addWidget(b);
    auto *ana = new QVBoxLayout(&w);
    ana->addLayout(form); ana->addLayout(butonlar); ana->addWidget(tablo);

    auto liste = [=] {
        tablo->setRowCount(0);
        QSqlQuery q("SELECT id, ad, yazar, stok FROM kitap ORDER BY ad");
        while (q.next()) {
            int r = tablo->rowCount(); tablo->insertRow(r);
            for (int c = 0; c < 4; ++c) tablo->setItem(r, c, new QTableWidgetItem(q.value(c).toString()));
        }
    };
    auto seciliId = [=] {
        auto s = tablo->selectionModel()->selectedRows();
        return s.isEmpty() ? -1 : tablo->item(s.first().row(), 0)->text().toInt();
    };
    auto kaydet = [=, &w](int id) {
        if (ad->text().trimmed().isEmpty() || yazar->text().trimmed().isEmpty()) {
            QMessageBox::warning(&w, "Eksik bilgi", "Kitap adı ve yazar girin."); return;
        }
        QSqlQuery q;
        q.prepare(id < 0 ? "INSERT INTO kitap(ad,yazar,stok) VALUES(?,?,?)" : "UPDATE kitap SET ad=?,yazar=?,stok=? WHERE id=?");
        q.addBindValue(ad->text().trimmed()); q.addBindValue(yazar->text().trimmed()); q.addBindValue(stok->value());
        if (id >= 0) q.addBindValue(id);
        if (!q.exec()) QMessageBox::warning(&w, "Hata", q.lastError().text());
        liste();
    };
    QObject::connect(ekle, &QPushButton::clicked, [=] { kaydet(-1); });
    QObject::connect(guncelle, &QPushButton::clicked, [=] { int id = seciliId(); if (id >= 0) kaydet(id); });
    QObject::connect(sil, &QPushButton::clicked, [=, &w] {
        int id = seciliId();
        if (id < 0 || QMessageBox::question(&w, "Sil", "Seçili kitap silinsin mi?") != QMessageBox::Yes) return;
        QSqlQuery q; q.prepare("DELETE FROM kitap WHERE id=?"); q.addBindValue(id); q.exec(); liste();
    });
    QObject::connect(tablo, &QTableWidget::cellClicked, [=](int r, int) {
        ad->setText(tablo->item(r, 1)->text()); yazar->setText(tablo->item(r, 2)->text());
        stok->setValue(tablo->item(r, 3)->text().toInt());
    });
    liste(); w.show();
    return app.exec();
}
