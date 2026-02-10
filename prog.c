#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct list{
	char *task;
	struct list* next;
};
void addTask(struct list **start)
{
	struct list *newTask = malloc(sizeof(struct list));
	if(newTask == 0)
	{
		printf("Memory failed to allocate\n");
		exit(1);
	}
	
	char buffer[200];
	printf("What would you like to do ?\n");
	if(fgets(buffer,sizeof(buffer),stdin))
	{
		buffer[strcspn(buffer, "\n")] = 0;
		newTask->task = malloc(strlen(buffer) + 1);
		if(newTask->task == 0)
		{
			printf("Memory failed to allocate\n");
			exit(1);
		}
		strcpy(newTask->task,buffer);
		newTask->next = 0;
	}
	else
	{
		printf("Error when reading input\n");
		exit(1);
	}
	
	
	if(*start == 0)
	{
		*start = newTask;
		return;
	}
	struct list* curr = *start;
	while(curr->next != 0)
		curr = curr->next;
	curr->next = newTask;
}

void viewTasks(struct list *start)
{
	struct list *curr = start;
	if(curr != 0 )
	{
		for(int i = 1;curr != 0; i ++)
			{
				printf("%d: %s\n",i,curr->task);
				curr = curr->next;
			}
		printf("\n");
	}
	else printf("Your to-do-list is empty\n");
}
void deleteTask(struct list **start,int number)
{
	struct list *curr = *start;
	if(curr == 0)
	{
		printf("Your to-do-list is empty\n");
		return;
	}

	if(number == 1)
	{
		*start = curr->next;
		free(curr->task);
		free(curr);
		return;
	}

	struct list *prev = NULL;
	for(int i = 1; curr != NULL && i < number ; i ++)
	{
		prev = curr;
		curr = curr->next;
	}
	if(curr == NULL)
	{
		printf("Error: The number you specified is larger than your list count\n");
        return;
	}
	prev->next = curr->next;
	free(curr->task);
	free(curr);
}
void freeList(struct list *start)
{
	struct list *prev = start;
	while(start != 0)
	{
		start = start->next;
		free(prev->task);
		free(prev);
		prev = start;
	}
}
int main()
{
	struct list *start = NULL;
	int n;
	while(1)
	{
		printf("Select an option\n1:Add 2:View 3:Delete 4:Exit\n");
		scanf("%d",&n);
		while (getchar() != '\n');
		switch (n)
		{
		case 1:
			{
				addTask(&start);
				break;
			}
		case 2:
			{
				viewTasks(start);
				break;
			}
		case 3:
			{
				printf("Which list number would you like to delete ?\n");
				int temp;
				scanf("%d",&temp);
				while (getchar() != '\n');
				deleteTask(&start,temp);
				break;
			}
		case 4:
			{
				freeList(start);
				return 0;
			}
		default:
			{
				printf("Error option you chose is not in the list\n");
				break;
			}
		}
	}
}
