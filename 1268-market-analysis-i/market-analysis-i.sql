/* Write your PL/SQL query statement below */
select U1.user_id as buyer_id,to_char(U1.join_date,'YYYY-MM-DD') as join_date ,nvl(S.orders_in_2019,0) as orders_in_2019 from  
Users U1 left outer join
(
Select O.buyer_id as buyer_id, count(*) as orders_in_2019
from Users U,Orders O, Items I
where U.user_id=O.buyer_id
and O.item_id=I.item_id
and (to_date(O.order_date,'YYYY-MM-DD') > '2018-12-31' and  to_date(O.order_date,'YYYY-MM-DD') < '2020-01-01')
group by O.buyer_id ) S 
on U1.user_id=S.buyer_id
order by U1.user_id