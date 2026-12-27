CREATE TABLE IF NOT EXISTS journal (
    id INTEGER NOT NULL PRIMARY KEY,
    fk_ledger_id INTEGER NOT NULL REFERENCES ledger(id) ON DELETE CASCADE,
    timestamp INTEGER NOT NULL DEFAULT (unixepoch()),
    description TEXT NOT NULL DEFAULT 'No description',
    amount INTEGER NOT NULL DEFAULT 0,
    consolidated INTEGER NOT NULL DEFAULT 0 CHECK(consolidated IN (0,1)),
    UNIQUE (id, fk_ledger_id)
);

CREATE INDEX IF NOT EXISTS journal_ledger_timestamp
ON journal (fk_ledger_id, timestamp);