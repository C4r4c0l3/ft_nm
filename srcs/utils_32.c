/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linkedllist.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenabbo <mbenabbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/31 13:37:03 by mbenabbo          #+#    #+#             */
/*   Updated: 2021/11/18 08:18:51 by mbenabbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_elf.h"
//nm: elf_corrupted_symname_overflow_10: invalid string offset 43435345 >= 476 for section `.strtab'

void    swap_nodes_32(s_node_32 **head_ref, s_node_32 *x, s_node_32 *y)
{
    if (x == y) return;

    s_node_32   *px = x->prev, *nx = x->next;
    s_node_32   *py = y->prev, *ny = y->next;

    /* --- hook neighbours to the opposite nodes --- */
    if (px)  px->next = y; else *head_ref = y;
    if (nx)  nx->prev = y;

    if (py)  py->next = x; else *head_ref = x;
    if (ny)  ny->prev = x;

    /* --- swap the two inner nodes’ own links --- */
    x->prev = py;  x->next = ny;
    y->prev = px;  y->next = nx;
}

void	delete_node_32(s_node_32 **head_ref, s_node_32 *del)
{
	if ((*head_ref) == NULL || del == NULL)
		return ;
	if (*head_ref == del)
		*head_ref = del->next;
	if (del->next != NULL)
		del->next->prev = del->prev;
	if (del->prev != NULL)
		del->prev->next = del->next;
	free(del);
	return ;
}

void	push_32(s_node_32 **head_ref, ft_nm32 *new_data)
{
	s_node_32	*new_node;

	new_node = (s_node_32 *)malloc(sizeof(s_node_32));
	if (!new_node)
		return ;
	new_node->data = new_data;
	new_node->next = (*head_ref);
	new_node->prev = NULL;
	if ((*head_ref) != NULL)
		(*head_ref)->prev = new_node;
	(*head_ref) = new_node;
}

void	insert_after_32(s_node_32 *prev_node, ft_nm32 *new_data)
{
	s_node_32	*new_node;

	new_node = (s_node_32 *)malloc(sizeof(s_node_32));
	if (!new_node)
		return ;
	new_node->next = prev_node->next;
	new_node->data = new_data;
	if (prev_node == NULL)
		return ;
	prev_node->next = new_node;
	new_node->prev = prev_node;
	if (new_node->next != NULL)
		new_node->next->prev = new_node;
}

void	append_32(s_node_32 **head_ref, ft_nm32 *new_data)
{
	s_node_32	*new_node;
	s_node_32	*last;

	last = (*head_ref);
	//display_list(head_ref);
	new_node = (s_node_32 *)malloc(sizeof(s_node_32));
	if (!new_node)
		return ;
	new_node->data = new_data;
	new_node->next = NULL;
	if (*head_ref == NULL)
	{
		new_node->prev = NULL;
		(*head_ref) = new_node;
		return ;
	}
	while (last->next != NULL){
		last = last->next;
	}
	last->next = new_node;
	new_node->prev = last;
	return ;
}

void	reverse_list_32(s_node_32 **head_ref)
{
	s_node_32	*temp;
	s_node_32	*current;

	temp = NULL;
	current = *head_ref;
	while (current != NULL)
	{
		temp = current->prev;
		current->prev = current->next;
		current->next = temp;
		current = current->prev;
	}
	if (temp != NULL)
		*head_ref = temp->prev;
}

int  get_len_llist_32(s_node_32 **head_ref)
{
	int len = 0;
	s_node_32 *current;
	s_node_32 *tmp;

	tmp = NULL;
	current = *head_ref;
	while(current != NULL)
	{
		tmp = current;
		current= tmp->next;
		len++;
	}
	return len;
}

void ft_putnbr_hex_digits_32(long addr, int *digits)
{
	if (addr >= 16)
	{
		*digits = *digits+1;
		ft_putnbr_hex_digits_32(addr/16, digits);
		addr = addr % 16;
	}
}

void 	ft_putnbr_hex_32(long addr)
{
	char hex[16] = "0123456789abcdef";
	if (addr >= 16)
	{
		ft_putnbr_hex_32(addr/16);
		addr = addr % 16;
	}
	if (addr  < 16)
		write(1, &hex[addr], 1);
}

void 	zeroing_32(char c, int n)
{
	int i = 0;
	
	while (i < n)
	{
		write(1, &c, 1);
		i++;
	}
}

void 	display_32(s_node_32 *node, nm_flags *flags)
{
	int i = 0;

	if (node->data->value == 0 &&\
		node->data->type != 'a' && node->data->type != 'T' &&\
		 node->data->type != 'n' && node->data->type != 't' &&\
			node->data->type != 'r' && node->data->type != 'N' && node->data->type != 'b' &&\
				node->data->type != 'D' && node->data->type != 'B' && node->data->type != 'V')
	    zeroing_32(' ', 8);
	else if (node->data->type == 'U')
		zeroing_32(' ', 8);
	else if (node->data->value == 0 && flags->a && node->data->type == 'a')
		zeroing_32('0', 8);
	else if (node->data->value == 0 && (node->data->type == 'n' || node->data->type == 'T' || node->data->type == 't' || \
				node->data->type == 'r' || node->data->type == 'V'))
		zeroing_32('0', 8);
	else{
		int digits = 1;
		ft_putnbr_hex_digits_32(node->data->value, &digits);
		int zeroing = 8 - digits; 
		while (i < zeroing) {
			char c = 48;
			write(1, &c, 1);
			i++;
		}
		ft_putnbr_hex_32(node->data->value);
	}
	ft_printf(" %c ", node->data->type);
	if (node->data->name)
		ft_printf("%s\n", node->data->name);
	else
		ft_printf("(null)\n");	
}

// take str as parameter to parse the flags 
void	display_list_32(s_node_32 **head_ref, nm_flags *flags)
{
	s_node_32 *current;
	s_node_32 *tmp;

	if (!flags->p)
		mergeSort_32(head_ref, 0, get_len_llist_32(head_ref) - 1, 0);
	if (flags->r)
	{
		mergeSort_32(head_ref, 0, get_len_llist_32(head_ref) - 1, 1);
		reverse_list_32(head_ref);
	}
	current = *head_ref;
	while (current != NULL)
	{
		/*Here we are going to check if the symbol should be displayed or not*/
		/*add conditions for u / g / a */
		if (current->data->type != 'a' && !current->data->section_name && !flags->g && !flags->u)
			display_32(current, flags);
		else if ((current->data->type == 'a' || current->data->section_name) && flags->a)
			display_32(current, flags);
		else if (flags->g && \
			((current->data->type <= 90 && current->data->type >= 65) || 
				(current->data->type == 'w' || current->data->type == 'W' ||\
					current->data->type == 'v' || current->data->type == 'V' ||\
						current->data->type == 'i' || current->data->type == 'u')) && \
							(current->data->type != 'N' || (current->data->type == 'N' && current->data->sym_type == STT_FUNC)))
			display_32(current, flags);
		else if (flags->u && \
					(current->data->type == 'w' || current->data->type == 'U' ||\
						current->data->type == 'v'))
			display_32(current, flags);
		tmp = current;
		current = tmp->next;
	}
	delete_list_32(head_ref, 1);
}
/*		if (current->data->value == 0)
    	    printf("%17s","");
    	else
    	    printf("%016lx ",current->data->value);
		printf("%c ", current->data->type);
		if (current->data->name)
			printf("%s\n", current->data->name);
		else
			printf("(null)\n");
*/
