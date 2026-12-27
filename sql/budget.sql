CREATE TABLE IF NOT EXISTS budgets (
    fk_account_id INTEGER NOT NULL,
    fk_ledger_id INTEGER NOT NULL,
    amount INTEGER NOT NULL,
    PRIMARY KEY (fk_ledger_id, fk_account_id),
    FOREIGN KEY (fk_account_id, fk_ledger_id) REFERENCES accounts (id, fk_ledger_id) ON DELETE CASCADE
);

CREATE INDEX IF NOT EXISTS budgets_account
ON budgets (fk_account_id);