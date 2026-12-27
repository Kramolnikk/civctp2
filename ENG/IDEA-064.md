# Compare rush prices across cities

Finding the cheapest order to finish used to mean selecting cities one at a time and remembering the prices. The National Manager's Status tab now has a coin column. Click its header to sort cities by the cost of the first order.

## Steps to reproduce

Open the National Manager with several different orders and empty queues.

1. Open Status. Compare each row with the total below the list when that city alone is selected.
2. Click the coin header twice to check both sort directions.
3. Select an affordable order and buy it. Check the city's row and total.

## Cause and verification

The original Activision table had five columns, including production and turns. The price used to appear only for the current selection. Each row and the total now use the same ownership and order eligibility checks.

When sorting by price, empty queues stay at the bottom in both directions. Orders with a known price sort by cost even if funds are insufficient. After purchase, both the row price and the total for that city change to dashes. The header uses the existing coin and translated tooltip.

![Prices in descending order](../assets/IDEA-064/status-pr-de.png)
