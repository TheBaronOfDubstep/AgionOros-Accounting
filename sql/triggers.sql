CREATE TRIGGER IF NOT EXISTS check_postings
BEFORE UPDATE OF consolidated ON journal
WHEN NEW.consolidated = 1 AND NOT EXISTS (
    SELECT 1
    FROM postings
    WHERE fk_journal_id = NEW.id
    GROUP BY fk_journal_id
    HAVING SUM(amount) = 0
       AND SUM(CASE WHEN amount > 0 THEN amount ELSE 0 END) = NEW.amount
)
BEGIN
    SELECT RAISE(ABORT, 'Postings do not balance or match the journal amount');
END;

CREATE TRIGGER IF NOT EXISTS consolidate_postings
AFTER UPDATE OF consolidated ON journal
WHEN NEW.consolidated = 1
BEGIN
    UPDATE postings SET consolidated = 1 WHERE fk_journal_id = NEW.id;
END;

CREATE TRIGGER IF NOT EXISTS posting_locked_update
BEFORE UPDATE ON postings
WHEN OLD.consolidated = 1
BEGIN
    SELECT RAISE(ABORT, 'Posting is read-only');
END;

CREATE TRIGGER IF NOT EXISTS posting_locked_delete
BEFORE DELETE ON postings
WHEN OLD.consolidated = 1 AND EXISTS (SELECT 1 FROM ledger WHERE id = OLD.fk_ledger_id)
BEGIN
    SELECT RAISE(ABORT, 'Posting is read-only');
END;

CREATE TRIGGER IF NOT EXISTS journal_locked_update
BEFORE UPDATE ON journal
WHEN OLD.consolidated = 1
BEGIN
    SELECT RAISE(ABORT, 'Journal entry is read-only');
END;

CREATE TRIGGER IF NOT EXISTS journal_locked_delete
BEFORE DELETE ON journal
WHEN OLD.consolidated = 1 AND EXISTS (SELECT 1 FROM ledger WHERE id = OLD.fk_ledger_id)
BEGIN
    SELECT RAISE(ABORT, 'Journal entry is read-only');
END;

CREATE TRIGGER IF NOT EXISTS posting_locked_insert
BEFORE INSERT ON postings
WHEN (SELECT consolidated FROM journal WHERE id = NEW.fk_journal_id) = 1
BEGIN
    SELECT RAISE(ABORT, 'Journal entry is read-only');
END;