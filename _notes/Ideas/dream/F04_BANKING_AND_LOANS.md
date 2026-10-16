# Banking and loans

Status: Draft
Priority: Medium
Type: Feature
Tags: banking, loans, finance, aircraft, facilities

## Purpose

Give the company access to simple financing without making the game a banking
simulator.

## Intended behavior

- The company operates through one operating cash account in v0.
- A loan is a contract with principal, interest, term, payment interval,
  outstanding balance, and status.
- Loan disbursement increases company working capital and creates a company
  liability.
- Repayments are split into principal and interest and create normal ledger
  transactions.
- A loan does not create a separate spendable credit account; debt remains a
  contract and a tracked liability.
- The first version uses one lender and fixed-rate products.
- General working capital is the main financing use case. Aircraft acquisition
  may later use leasing or contract jobs instead of requiring aircraft loans.
- Facility financing can be added without changing the finance source-of-truth
  model.

## Boundaries

Credit scores, competing banks, collateral repossession, refinancing,
bankruptcy, personal loans, variable interest rates, and complex aircraft
leasing are later extensions.

The first version should support healthy repayment and a clear overdue state;
it should not punish the player with opaque or catastrophic consequences.

## Dependencies

This depends on the finance ledger from `F00`. It can later integrate with the
aircraft market (`F02`) and facility ownership without becoming a prerequisite
for either feature.

## Weight

```text
Gameplay impact:   Medium
Player visibility: Medium
Effort:            Medium
Risk:              Medium
Priority:          Medium
```
