
class Solution:
    def sortList(self, head: ListNode | None) -> ListNode | None:
        def merge(l1: ListNode | None, l2: ListNode | None):
            dummy = ListNode()
            curr = dummy
            while l1 and l2:
                if l1.val <= l2.val:
                    curr.next = l1
                    l1 = l1.next
                else:
                    curr.next = l2
                    l2 = l2.next

                curr = curr.next    

            # Attach any remaining nodes
            if l1 is None:
                curr.next = l2

            if l2 is None:
                curr.next = l1    

            return dummy.next

        def divide(node): 

            if node is None or node.next is None:
                return node
                
            slow = fast = node
            prev = None
            while fast and fast.next:
                prev = slow
                slow = slow.next
                fast = fast.next.next

            prev.next = None
            left = divide(node)
            right = divide(slow)

            return merge(left,right)
        return divide(head)    