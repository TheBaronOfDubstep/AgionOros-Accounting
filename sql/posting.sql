CREATE TABLE IF NOT EXISTS postings (
    fk_account_id INTEGER NOT NULL,
    fk_journal_id INTEGER NOT NULL,
    fk_ledger_id INTEGER NOT NULL,
    amount INTEGER NOT NULL DEFAULT 0,
    consolidated INTEGER NOT NULL DEFAULT 0 CHECK (consolidated IN (0,1)),
    PRIMARY KEY (fk_journal_id, fk_account_id, fk_ledger_id),
    FOREIGN KEY (fk_account_id, fk_ledger_id) REFERENCES accounts (id, fk_ledger_id) ON DELETE CASCADE,
    FOREIGN KEY (fk_journal_id, fk_ledger_id) REFERENCES journal (id, fk_ledger_id) ON DELETE CASCADE
);

CREATE INDEX IF NOT EXISTS postings_account
ON postings (fk_account_id, fk_ledger_id);