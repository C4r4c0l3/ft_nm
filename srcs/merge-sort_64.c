#include "ft_elf.h"


ft_nm64    *indexOperator_64(s_node_64 **head_ref, int index)
{
    s_node_64 *current;
    s_node_64 *tmp;
    int i = 0; 

    current = *head_ref;
    tmp = NULL;
    while (current != NULL && i < index)
    {
        tmp = current;
        current = tmp->next;
        i++;
    }
    //printf("INDEX OP %s  %d\n", current->data->name, index);
    if (current == NULL)
        return NULL;
    return current->data;
}

void        delete_list_64(s_node_64 **head_ref, int data)
{
    s_node_64 *current;
    s_node_64 *tmp;

    tmp = NULL;
    current = *head_ref;
    while (current != NULL)
    {
        tmp = current;
        current = tmp->next;
        if (data)
            free(tmp->data);
        delete_node_64(head_ref, tmp);
    }
}

s_node_64 *getNodeAt_64(s_node_64 **head_ref, int index)
{
    s_node_64 *current;
    s_node_64 *tmp;
    int i = 0;

    current = *head_ref;
    tmp = NULL;
    while (current != NULL && i < index) 
    {
        tmp = current;
        current = tmp->next;
        i++;
    }
    return current;
}

const char *skip_64(const char *str) {
    int i = 0;

    if (!str)
        return str;
    while (str[i] == '_')
        i++;
    while (str[i] == '(')
        i++;
    while (str[i] == '.')
        i++;
    return &str[i];
}

/*
Names are case blind
underscores are skipped
but for the same names, underscores counts
*/
void    merge_64_reverse(s_node_64 **head_ref, int l, int m, int r)
{
    int i, j;
    
    int n1 = m - l + 1; 
    int n2 = r - m;

    s_node_64 *L, *R, *current, *tmp;
    L = NULL;
    R = NULL;
    current = *head_ref;
    tmp = NULL;
    for (i = 0; i < n1; i++)
        append_64(&L, indexOperator_64(head_ref, (l + i)));
    for (j = 0; j < n2; j++)
        append_64(&R, indexOperator_64(head_ref, (m + 1 + j)));
    i = 0;
    j = 0;
    current = getNodeAt_64(head_ref, l);
    while (current != NULL && i < n1 && j < n2)
    {
        tmp = current;
        ft_nm64 *data_L = indexOperator_64(&L, i);
        ft_nm64 *data_R = indexOperator_64(&R, j);
        if (!data_L->name)
            data_L->name = "(null)";
        if (!data_R->name)
            data_R->name = "(null)";
        if (ft_strcasecmp(skip_64(data_L->name), skip_64(data_R->name)) < 0){
            tmp->data = data_L;
            i++;
        }
        else if (ft_strcasecmp(skip_64(data_L->name), skip_64(data_R->name)) == 0 && data_L->value < data_R->value)
        {
            //ft_printf("little by %s\n", data_L->name);
            tmp->data = data_R;
            j++;
        }
        else if (ft_strcasecmp(skip_64(data_L->name), skip_64(data_R->name)) == 0 && ft_strcasecmp_edge_case(data_L->name, data_R->name) <= 0)
        {
            /*
            
            0000000000004008 D __data_start
            0000000000004008 W data_start

            */
            tmp->data = data_L;
            i++;
        }
        else {
            tmp->data = data_R;
            j++;
        }
        current = tmp->next;
    }
    while (current != NULL && i < n1)
    {
        tmp = current;
        tmp->data = indexOperator_64(&L, i);
        i++;
        current = tmp->next;
    }
    while (current != NULL && j < n2)
    {
        tmp = current;
        tmp->data = indexOperator_64(&R, j);
        j++;
        current = tmp->next;
    }
    delete_list_64(&L, 0);
    delete_list_64(&R, 0);
}

void    merge_64(s_node_64 **head_ref, int l, int m, int r)
{
    int i, j;
    
    int n1 = m - l + 1; 
    int n2 = r - m;

    s_node_64 *L, *R, *current, *tmp;
    L = NULL;
    R = NULL;
    current = *head_ref;
    tmp = NULL;
    for (i = 0; i < n1; i++)
        append_64(&L, indexOperator_64(head_ref, (l + i)));
    for (j = 0; j < n2; j++)
        append_64(&R, indexOperator_64(head_ref, (m + 1 + j)));
    i = 0;
    j = 0;
    current = getNodeAt_64(head_ref, l);
    while (current != NULL && i < n1 && j < n2)
    {
        tmp = current;
        ft_nm64 *data_L = indexOperator_64(&L, i);
        ft_nm64 *data_R = indexOperator_64(&R, j);
        if (!data_L->name)
            data_L->name = "(null)";
        if (!data_R->name)
            data_R->name = "(null)";
        if (ft_strcasecmp(skip_64(data_L->name), skip_64(data_R->name)) < 0){
            tmp->data = data_L;
            i++;
        }
        else if (ft_strcasecmp(skip_64(data_L->name), skip_64(data_R->name)) == 0 && ft_strcasecmp_edge_case(data_L->name, data_R->name) <= 0)
        {
            /*
            
            0000000000004008 D __data_start
            0000000000004008 W data_start

            */
            tmp->data = data_L;
            i++;
        }
        else {
            tmp->data = data_R;
            j++;
        }
        current = tmp->next;
    }
    while (current != NULL && i < n1)
    {
        tmp = current;
        tmp->data = indexOperator_64(&L, i);
        i++;
        current = tmp->next;
    }
    while (current != NULL && j < n2)
    {
        tmp = current;
        tmp->data = indexOperator_64(&R, j);
        j++;
        current = tmp->next;
    }
    delete_list_64(&L, 0);
    delete_list_64(&R, 0);
}

void    mergeSort_64(s_node_64 **head_ref, int l, int r, int reverse)
{
    if (l < r) {
        if (reverse) {
            int m =  l + (r - l) / 2;
            mergeSort_64(head_ref, l, m, reverse);
            mergeSort_64(head_ref, m + 1, r, reverse);
            merge_64_reverse(head_ref, l, m, r);
        }
        else
        {
            int m =  l + (r - l) / 2;
            mergeSort_64(head_ref, l, m, reverse);
            mergeSort_64(head_ref, m + 1, r, reverse);
            merge_64(head_ref, l, m, r);
        }
    }
}