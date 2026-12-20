// =====================================
// MAIN STYLING - OLD MONEY THEME
// =====================================

setStyleSheet(
    "QWidget {"
    " background-color: #F5F1E8;"
    " color: #34483F;"
    " font-family: Arial;"
    " font-size: 14px;"
    "}"

    "QLabel {"
    " font-size: 15px;"
    " font-weight: bold;"
    " color: #52665A;"
    "}"

    "QTextEdit {"
    " background-color: #FFFFFF;"
    " color: #34483F;"
    " border: 2px solid #D8D0C2;"
    " border-radius: 12px;"
    " padding: 10px;"
    " font-size: 15px;"
    "}"

    "QSpinBox {"
    " background-color: #FFFFFF;"
    " color: #34483F;"
    " border: 2px solid #D8D0C2;"
    " border-radius: 8px;"
    " padding: 7px;"
    "}"

    "QPushButton {"
    " background-color: #52665A;"
    " color: white;"
    " border: none;"
    " border-radius: 12px;"
    " padding: 12px 25px;"
    " font-size: 16px;"
    " font-weight: bold;"
    "}"

    "QPushButton:hover {"
    " background-color: #718675;"
    "}"

    "QTableWidget {"
    " background-color: #FFFFFF;"
    " alternate-background-color: #F0ECE3;"
    " color: #34483F;"
    " border: 2px solid #D8D0C2;"
    " border-radius: 10px;"
    " gridline-color: #E5DED1;"
    " font-size: 14px;"
    "}"

    "QHeaderView::section {"
    " background-color: #34483F;"
    " color: white;"
    " padding: 10px;"
    " font-weight: bold;"
    " border: none;"
    "}"

    "QScrollArea {"
    " border: none;"
    " background-color: #F5F1E8;"
    "}"
);


// =====================================
// ORIGINAL ANALYZE BUTTON CONNECTION
// =====================================

connect(
    analyzeButton,
    &QPushButton::clicked,
    this,
    &TrendingHashtags::analyzePosts
);


// =====================================
// SAVE DATA INTO BINARY FILE
// =====================================

connect(analyzeButton, &QPushButton::clicked, this, [=]()
{
    string posts = postInput->toPlainText().toStdString();

    // Check empty input
    if (posts.empty() ||
        posts.find_first_not_of(" \n\r\t") == string::npos)
    {
        return;
    }

    // Open binary file in append mode
    ofstream file("saved_data.bin", ios::binary | ios::app);

    if (!file)
    {
        QMessageBox::warning(
            this,
            "Error",
            "Cannot open binary file."
        );

        return;
    }

    // Function to save a string
    auto writeString = [&](string str)
    {
        uint32_t length =
            static_cast<uint32_t>(str.length());

        file.write(reinterpret_cast<const char*>(&length), sizeof(length));
        file.write(str.c_str(), length);
    };

    // Save original posts
    writeString(posts);

    // Save K
    int k = kInput->value();
    file.write(reinterpret_cast<const char*>(&k), sizeof(k));

    // Save hashtags
    int hashtagCount = hashtagTable->rowCount();
    file.write(reinterpret_cast<const char*>(&hashtagCount), sizeof(hashtagCount));

    for (int i = 0; i < hashtagCount; i++)
    {
        string hashtag =
            hashtagTable->item(i, 0)->text().toStdString();

        int frequency =
            hashtagTable->item(i, 1)->text().toInt();

        writeString(hashtag);
        file.write(reinterpret_cast<const char*>(&frequency), sizeof(frequency));
    }

    // Save words
    int wordCount = wordTable->rowCount();
    file.write(reinterpret_cast<const char*>(&wordCount), sizeof(wordCount));

    for (int i = 0; i < wordCount; i++)
    {
        string word =
            wordTable->item(i, 0)->text().toStdString();

        int frequency =
            wordTable->item(i, 1)->text().toInt();

        writeString(word);
        file.write(reinterpret_cast<const char*>(&frequency), sizeof(frequency));
    }

    file.close();
});
