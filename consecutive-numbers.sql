SELECT
  DISTINCT l1.num AS ConsecutiveNums
FROM
  Logs l1
JOIN Logs l2
  ON l2.id = l1.id + 1
JOIN Logs l3
  ON l3.id = l1.id + 2
WHERE
  l2.num = l1.num
  AND l3.num = l1.num
