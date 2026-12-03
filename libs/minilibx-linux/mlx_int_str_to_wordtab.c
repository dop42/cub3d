/*
** mlx_int_str_to_wordtab.c for MinilibX in 
** 
** Made by Charlie Root
** Login   <ol@epitech.net>
** 
** Started on  Wed Sep 13 11:36:09 2000 Charlie Root
** Last update Fri Dec 14 11:02:09 2001 Charlie Root
*/


#include	"mlx_int.h"


int mlx_int_str_str(char *str, char *find, int len)
{
  int size;
  int pos;

  size = strlen(find);
  if (size == 0 || len < size)
    return (-1);
  pos = 0;
  while (pos <= len - size)
    {
      if (memcmp(str + pos, find, size) == 0)
        return (pos);
      ++pos;
    }
  return (-1);
}

int mlx_int_str_str_cote(char *str, char *find, int len)
{
  int size;
  int pos;
  int quoted;

  size = strlen(find);
  if (size == 0 || len < size)
    return (-1);
  pos = 0;
  quoted = 0;
  while (pos <= len - size)
    {
      if (!quoted && memcmp(str + pos, find, size) == 0)
        return (pos);
      if (str[pos] == '"')
        quoted = !quoted;
      else if (quoted && str[pos] == '\\' && pos + 1 < len)
        ++pos;
      ++pos;
    }
  return (-1);
}

char	**mlx_int_str_to_wordtab(char *str)
{
  char	**tab;
  int	pos;
  int	nb_word;
  int	len;

  len = strlen(str);
  nb_word = 0;
  pos = 0;
  while (pos<len)
  {
    while (*(str+pos)==' ' || *(str+pos)=='\t')
      pos ++;
    if (*(str+pos))
      nb_word ++;
    while (*(str+pos) && *(str+pos)!=' ' && *(str+pos)!='\t')
      pos ++;
  }
  if (!(tab = malloc((1+nb_word)*sizeof(*tab))))
    return ((char **)0);
  nb_word = 0;
  pos = 0;
  while (pos<len)
    {
      while (*(str+pos)==' ' || *(str+pos)=='\t')
	{
	  *(str+pos) = 0;
	  pos ++;
	}
      if (*(str+pos))
	{
	  tab[nb_word] = str+pos;
	  nb_word ++;
	}
      while (*(str+pos) && *(str+pos)!=' ' && *(str+pos)!='\t')
	pos ++;
    }
  tab[nb_word] = 0;
  return (tab);
}
