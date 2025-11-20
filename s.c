#include <stdio.h>
#include <stdlib.h>

unsigned char main_table[9][9];
unsigned char temp_table[9][9][9];

void print_table(unsigned char table[9][9])
{
    char i,j;

    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

void parse_input(char *input_table)
{
    char i,j;
    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            main_table[i][j]=input_table[i*9+j]-'0';
        }
    }
}

// Set a [9][9] table to 0
void clear_table(unsigned char table[9][9])
{
    char i,j;

    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            table[i][j]=0;
        }
    }
}

// return the square number for a particular line/column
char find_square(char line, char column)
{
    return (column/3) + 3*(line/3);
}

// set a line to 1
void set_line(unsigned char table[9][9],char line)
{
    char i;

    for(i=0; i<9; i++)
    {
        table[line][i] = 1;
    }
}

// set a column to 1
void set_column(unsigned char table[9][9], char column)
{
    char i;

    for(i=0; i<9; i++)
    {
        table[i][column] = 1;
    }
}

// set a square to 1
void set_square(unsigned char table[9][9], char square)
{
    char i,j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if(find_square(i,j) == square)
                table[i][j]=1;
        }
    }
}

// set a line to 1 except for a square
void set_line_except_square(unsigned char table[9][9], char line, char square)
{
    char i;
    for (i=0; i<9; i++)
    {
        if (find_square(line, i) != square)
            table[line][i] = 1;
    }
}

// set a column to 1 except for a square
void set_column_except_square(unsigned char table[9][9], char column, char square)
{
    char i;
    for (i=0; i<9; i++)
    {
        if (find_square(i, column) != square)
            table[i][column] = 1;
    }
}

// set a square except for a line
void set_square_except_line(unsigned char table[9][9], char square, char line)
{
    char i, j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if((find_square(i,j) == square) && (i!=line))
                table[i][j]=1;
        }
    }
}

// set a square except for a column
void set_square_except_column(unsigned char table[9][9], char square, char column)
{
    char i, j;
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if((find_square(i,j) == square) && (j!=column))
                table[i][j]=1;
        }
    }
}

// find a unique possibility on a line
char find_unique_line_x(unsigned char table[9][9], char line)
{
    char res = -1;
    char i;

    for(i=0;i<9;i++)
    {
        if (table[line][i] == 2)
            return -1;
        if (table[line][i] == 0)
            if (res == -1)
                res = i;
            else
                return -1;
    }
    return res;
}

// go through all lines to find unique possitilibities
char find_unique_line(unsigned char mask[9][9], unsigned char result[9][9], char value)
{
    char i;
    char res;
    char changed = 0;

    for (i=0; i<9; i++)
    {
        res = find_unique_line_x(mask,i);
        if (res != -1)
        {
            result[i][res] = value;
            printf("l-set (%d,%d) to %d\n", i, res, value);
            mask[i][res] = 2;
            changed = 1;
        }
    }
    return changed;
}

// find a unique possibility on a column
char find_unique_column_x(unsigned char table[9][9],char column)
{
    char res =-1;
    char i;

    for(i=0;i<9;i++)
    {
        if (table[i][column] == 2)
            return -1;
        if (table[i][column] == 0)
            if (res == -1)
                res = i;
            else
                return -1;
    }
    return res;
}

// go through all columns to find unique possibilities
char find_unique_column(unsigned char mask[9][9], unsigned char result[9][9], char value)
{
    char i;
    char res;
    char changed = 0;

    for (i=0; i<9; i++)
    {
        res = find_unique_column_x(mask,i);
        if (res != -1)
        {
            result[res][i] = value;
            printf("c-set (%d,%d) to %d\n", res, i, value);
            mask[res][i] = 2;
            changed = 1;
        }
    }
    return changed;
}

// find a unique possibility within a square
char find_unique_square_x(unsigned char table[9][9], char square)
{
    char res =-1;
    char i,j;

    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if (find_square(i,j) == square)
            {
                if (table[i][j] == 2)
                    return -1;
                if (table[i][j] == 0)
                {
                    if (res == -1)
                        res = (i*9)+j;
                    else
                        return -1;
                }
            }
        }
    }
    return res;
}

// go through all squares to find unique possibilities
char find_unique_square(unsigned char mask[9][9], unsigned char result[9][9], char value)
{
    char i;
    char res;
    char changed = 0;

    for (i=0; i<9; i++)
    {
        res = find_unique_square_x(mask,i);
        if (res != -1)
        {
            result[res/9][res%9] = value;
            printf("s-set (%d,%d) to %d\n", res/9, res%9, value);
            mask[res/9][res%9] = 2;
            changed = 1;
        }
    }
    return changed;
}

// find if a cell can contain only one value
char find_unique_possibility_x_y(unsigned char table[9][9][9], char i, char j)
{
    char k;
    char res = -1;

    for (k=0; k<9; k++)
    {
        if (table[k][i][j] == 0)
            if (res == -1)
                res = k+1;
            else
                return -1;
    }
    return res;
}

// go through all cells to find those which can get only one value
char find_unique_possibility(unsigned char table[9][9][9], unsigned char result[9][9])
{
    char i,j;
    char res;

    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            res = find_unique_possibility_x_y(table, i, j);
            if (res != -1)
            {
                result[i][j] = res;
                printf("u-set (%d,%d) to %d\n", i, j, res);
                return 1;
            }
        }
    }
    return 0;
}

// find if a value as only possibilities on a particular line within a square
char find_forced_line_x(unsigned char table[9][9], char square)
{
    char i,j;
    char res = -1;

    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            if (find_square(i,j) == square)
            {
                if (table[i][j] == 0)
                {
                    if ((res == -1) || (res == i))
                        res = i;
                    else
                        return -1;
                }
            }
        }
    }
    return res;
}

// go through all lines see above
void find_forced_lines(unsigned char table[9][9])
{
    char i;
    char res;

    for (i=0; i<9; i++)
    {
        res = find_forced_line_x(table, i);
        if (res != -1)
        {
            printf("found forced line %d, square %d\n", res, i);
            set_line_except_square(table, res, i);
        }
    }
}

// find if a value as only possibilities on a particular column within a square
char find_forced_column_x(unsigned char table[9][9], char square)
{
    char i,j;
    char res = -1;

    for (i=0; i<9; i++)
    {
        for (j=0; j<9; j++)
        {
            if (find_square(i,j) == square)
            {
                if (table[i][j] == 0)
                {
                    if ((res == -1) || (res == j))
                        res = j;
                    else
                        return -1;
                }
            }
        }
    }
    return res;
}

// go through all columns see above
void find_forced_columns(unsigned char table[9][9])
{
    char i;
    char res;

    for (i=0; i<9; i++)
    {
        res = find_forced_column_x(table, i);
        if (res != -1)
        {
            printf("found forced oolumn %d, square %d\n", res, i);
            set_column_except_square(table, res, i);
        }
    }
}

// find if a value needs to be in a particular square for a given line
char find_forced_square_on_line_x(unsigned char table[9][9], char line)
{
    char i;
    char res=-1;

    for (i=0; i<9; i++)
    {
        if (table[line][i] == 0)
        {
            if ((res == -1) || (res == find_square(line, i)))
            {
                res = find_square(line, i);
            }
            else
            {
                return -1;
            }
        }
    }
    return res;
}

// go through all lines see above
void find_forced_square_on_line(unsigned char table[9][9])
{
    char i;
    char res;
    for (i=0; i<9; i++)
    {
        res = find_forced_square_on_line_x(table, i);
        if (res != -1)
        {
            printf("found that line %d is in square %d\n", i, res);
            set_square_except_line(table, res, i);
        }
    }
}

// find is a value needs to be in a particular square for a given column
char find_forced_square_on_column_x(unsigned char table[9][9], char column)
{
    char i;
    char res=-1;

    for (i=0; i<9; i++)
    {
        if (table[i][column] == 0)
        {
            if ((res == -1) || (res == find_square(i, column)))
            {
                res = find_square(i, column);
            }
            else
            {
                return -1;
            }
        }
    }
    return res;
}

// go through all columns see above
void find_forced_square_on_column(unsigned char table[9][9])
{
    char i;
    char res;
    for (i=0; i<9; i++)
    {
        res = find_forced_square_on_column_x(table, i);
        if (res != -1)
        {
            printf("found that column %d is in square %d\n", i, res);
            set_square_except_column(table, res, i);
        }
    }
}

// find pairs of values on a given line
void find_pairs_on_line_x(unsigned char table[9][9][9], char line)
{
    char i,j; // we'll try to find two spots on the line that can hold those values and only those
    char k; // that's the column index
    char l;
    char index;

    for (i=0; i<8; i++)
    {
        for (j=i+1; j<9; j++)
        {
            index = -1;
            for (k=0; k<9; k++)
            {
                if ((table[i][line][k] != 0) && (table[j][line][k] != 0))
                {
                    continue;
                }
                for (l=0; l<9; l++)
                {
                    if ((l!=i) && (l!=j) && (table[l][line][k] == 0))
                    {
                        break;
                    }
                }
                if (l==9)
                {
                    if (index == -1)
                    {
                        index=k;
                    }
                    else
                    {
                        for (l=0; l<9; l++)
                        {
                            if ((l!=index) && (l!=k))
                            {
                                if ((table[i][line][l] == 0) || (table[j][line][l] == 0))
                                    printf("found one pair on line %d, index %d and %d for values %d and %d\n", line, index, k, i+1, j+1);
                                table[i][line][l] = 1;
                                table[j][line][l] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all lines see above
void find_pairs_on_line(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_pairs_on_line_x(table, i);
    }
}

// find pairs of values on a given column
void find_pairs_on_column_x(unsigned char table[9][9][9], char column)
{
    char i,j; // we'll try to find two spots on the line that can hold those values and only those
    char k; // that's the line index
    char l;
    char index;

    for (i=0; i<8; i++)
    {
        for (j=i+1; j<9; j++)
        {
            index = -1;
            for (k=0; k<9; k++)
            {
                if ((table[i][k][column] != 0) && (table[j][k][column] != 0))
                {
                    continue;
                }
                for (l=0; l<9; l++)
                {
                    if ((l!=i) && (l!=j) && (table[l][k][column] == 0))
                    {
                        break;
                    }
                }
                if (l==9)
                {
                    if (index == -1)
                    {
                        index=k;
                    }
                    else
                    {
                        for (l=0; l<9; l++)
                        {
                            if ((l!=index) && (l!=k))
                            {
                                if ((table[i][l][column] == 0) || (table[j][l][column] == 0))
                                    printf("found one pair on column %d, index %d and %d, for values %d and %d\n", column, index, k, i+1, j+1);
                                table[i][l][column] = 1;
                                table[j][l][column] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all lines see above
void find_pairs_on_column(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_pairs_on_column_x(table, i);
    }
}

// find tierce of values on a given line
void find_tierces_on_line_x(unsigned char table[9][9][9], char line)
{
    char i,j,k; // we'll try to find three spots on the line that can hold those values and only those
    char l; // that's the column index
    char m;
    char index1, index2;

    for (i=0; i<7; i++)
    {
        for (j=i+1; j<8; j++)
        {
            for (k=j+1; k<9; k++)
            {
                index1 = -1;
                index2 = -1;
                for (l=0; l<9; l++)
                {
                    if ((table[i][line][l] != 0) && (table[j][line][l] != 0) && (table[k][line][l] != 0))
                    {
                        continue;
                    }
                    for (m=0; m<9; m++)
                    {
                        if ((m!=i) && (m!=j) && (m!=k) && (table[m][line][l] == 0))
                        {
                            break;
                        }
                    }
                    if (m==9)
                    {
                        if (index1 == -1)
                        {
                            index1=l;
                        }
                        else if (index2 == -1)
                        {
                            index2=l;
                        }
                        else
                        {
                            for (m=0; m<9; m++)
                            {
                                if ((m!=index1) && (m!=index2) && (m!=l))
                                {
                                    if ((table[i][line][m] == 0) || (table[j][line][m] == 0) || (table[k][line][m] == 0))
                                        printf("found one tierce on line %d, index %d and %d and %d for values %d and %d and %d\n", line, index1, index2, l, i+1, j+1, k+1);
                                    table[i][line][m] = 1;
                                    table[j][line][m] = 1;
                                    table[k][line][m] = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all lines see above
void find_tierces_on_line(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_tierces_on_line_x(table, i);
    }
}

// find tierce of values on a given column
void find_tierces_on_column_x(unsigned char table[9][9][9], char column)
{
    char i,j,k; // we'll try to find three spots on the column that can hold those values and only those
    char l; // that's the line index
    char m;
    char index1, index2;

    for (i=0; i<7; i++)
    {
        for (j=i+1; j<8; j++)
        {
            for (k=j+1; k<9; k++)
            {
                index1 = -1;
                index2 = -1;
                for (l=0; l<9; l++)
                {
                    if ((table[i][l][column] != 0) && (table[j][l][column] != 0) && (table[k][l][column] != 0))
                    {
                        continue;
                    }
                    for (m=0; m<9; m++)
                    {
                        if ((m!=i) && (m!=j) && (m!=k) && (table[m][l][column] == 0))
                        {
                            break;
                        }
                    }
                    if (m==9)
                    {
                        if (index1 == -1)
                        {
                            index1=l;
                        }
                        else if (index2 == -1)
                        {
                            index2=l;
                        }
                        else
                        {
                            for (m=0; m<9; m++)
                            {
                                if ((m!=index1) && (m!=index2) && (m!=l))
                                {
                                    if ((table[i][m][column] == 0) || (table[j][m][column] == 0) || (table[k][m][column] == 0))
                                        printf("found one tierce on line %d, index %d and %d and %d for values %d and %d and %d\n", column, index1, index2, l, i+1, j+1, k+1);
                                    table[i][m][column] = 1;
                                    table[j][m][column] = 1;
                                    table[k][m][column] = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all lines see above
void find_tierces_on_column(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_tierces_on_column_x(table, i);
    }
}

// find forte of values on a given line
void find_fortes_on_line_x(unsigned char table[9][9][9], char line)
{
    char i,j,k,l; // we'll try to find four spots on the line that can hold those values and only those
    char m; // that's the column index
    char n;
    char index1, index2, index3;

    for (i=0; i<6; i++)
    {
        for (j=i+1; j<7; j++)
        {
            for (k=j+1; k<8; k++)
            {
                for (l=k+1; l<9; l++)
                {
                    index1 = -1;
                    index2 = -1;
                    index3 = -1;
                    for (m=0; m<9; m++)
                    {
                        if ((table[i][line][m] != 0) && (table[j][line][m] != 0) && (table[k][line][m] != 0) && (table[l][line][m] != 0))
                            continue;
                        for (n=0; n<9; n++)
                        {
                            if ((n!=i) && (n!=j) && (n!=k) && (n!=l) && (table[n][line][m] == 0))
                                break;
                        }
                        if (n==9)
                        {
                            if (index1 == -1)
                            {
                                index1=m;
                            }
                            else if (index2 == -1)
                            {
                                index2=m;
                            }
                            else if (index3 == -1)
                            {
                                index3=m;
                            }
                            else
                            {
                                for (n=0; n<9; n++)
                                {
                                    if ((n!=index1) && (n!=index2) && (n!=index3) && (n!=m))
                                    {
                                        if ((table[i][line][n] == 0) || (table[j][line][n] == 0) || (table[k][line][n] == 0) || (table[l][line][n] == 0))
                                            printf("found one forte on line %d, index %d and %d and %d and %d for values %d and %d and %d and %d\n", line, index1, index2, index3, m, i+1, j+1, k+1, l+1);
                                        table[i][line][n] = 1;
                                        table[j][line][n] = 1;
                                        table[k][line][n] = 1;
                                        table[l][line][n] = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all lines see above
void find_fortes_on_line(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_fortes_on_line_x(table, i);
    }
}

// find forte of values on a given column
void find_fortes_on_column_x(unsigned char table[9][9][9], char column)
{
    char i,j,k,l; // we'll try to find four spots on the column that can hold those values and only those
    char m; // that's the column index
    char n;
    char index1, index2, index3;

    for (i=0; i<6; i++)
    {
        for (j=i+1; j<7; j++)
        {
            for (k=j+1; k<8; k++)
            {
                for (l=k+1; l<9; l++)
                {
                    index1 = -1;
                    index2 = -1;
                    index3 = -1;
                    for (m=0; m<9; m++)
                    {
                        if ((table[i][m][column] != 0) && (table[j][m][column] != 0) && (table[k][m][column] != 0) && (table[l][m][column] != 0))
                            continue;
                        for (n=0; n<9; n++)
                        {
                            if ((n!=i) && (n!=j) && (n!=k) && (n!=l) && (table[n][m][column] == 0))
                                break;
                        }
                        if (n==9)
                        {
                            if (index1 == -1)
                            {
                                index1=m;
                            }
                            else if (index2 == -1)
                            {
                                index2=m;
                            }
                            else if (index3 == -1)
                            {
                                index3=m;
                            }
                            else
                            {
                                for (n=0; n<9; n++)
                                {
                                    if ((n!=index1) && (n!=index2) && (n!=index3) && (n!=m))
                                    {
                                        if ((table[i][n][column] == 0) || (table[j][n][column] == 0) || (table[k][n][column] == 0) || (table[l][n][column] == 0))
                                            printf("found one forte on column %d, index %d and %d and %d and %d for values %d and %d and %d and %d\n", column, index1, index2, index3, m, i+1, j+1, k+1, l+1);
                                        table[i][n][column] = 1;
                                        table[j][n][column] = 1;
                                        table[k][n][column] = 1;
                                        table[l][n][column] = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


// go through all columns see above
void find_fortes_on_column(unsigned char table[9][9][9])
{
    char i;

    for (i=0; i<9; i++)
    {
        find_fortes_on_column_x(table, i);
    }
}



int main(int argc, void *argv[])
{
    char test=1, i, j;
    char hole=1;
    char changed = 0;

    if (argc != 2)
        exit(-1);
    parse_input((char *)argv[1]);
    printf("input :\n");
    print_table(main_table);

    while(hole)
    {
        hole = 0;
        clear_table(temp_table[test-1]);

        for (i=0; i<9; i++)
        {
            for (j=0; j<9; j++)
            {
                if (main_table[i][j] == 0)
                    hole = 1;
                else
                    temp_table[test-1][i][j] = 1;
                if (main_table[i][j] == test)
                {
                    set_line(temp_table[test-1],i);
                    set_column(temp_table[test-1],j);
                    set_square(temp_table[test-1],find_square(i, j));
                }
            }
        }
        printf("test %d :\n", test);
        print_table(temp_table[test-1]);
        find_forced_lines(temp_table[test-1]);
        find_forced_columns(temp_table[test-1]);
        find_forced_square_on_line(temp_table[test-1]);
        find_forced_square_on_column(temp_table[test-1]);
        changed |= find_unique_line(temp_table[test-1], main_table, test);
        changed |= find_unique_column(temp_table[test-1], main_table, test);
        changed |= find_unique_square(temp_table[test-1], main_table, test);
        test++;
        if (test == 10)
        {
            if (!changed)
            {
                if(find_unique_possibility(temp_table, main_table) == 0)
                {
                    find_pairs_on_line(temp_table);
                    find_pairs_on_column(temp_table);
                    find_tierces_on_line(temp_table);
                    find_tierces_on_column(temp_table);
                    find_fortes_on_line(temp_table);
                    find_fortes_on_column(temp_table);

                    char changed2, changed3;
                    do {
                        changed2 = 0;
                        for (i = 1; i<10; i++)
                        {
                            printf("test2 %d :\n", i);
                            print_table(temp_table[i-1]);
                            find_forced_lines(temp_table[i-1]);
                            find_forced_columns(temp_table[i-1]);
                            find_forced_square_on_line(temp_table[i-1]);
                            find_forced_square_on_column(temp_table[i-1]);
                            changed2 |= find_unique_line(temp_table[i-1], main_table, i);
                            changed2 |= find_unique_column(temp_table[i-1], main_table, i);
                            changed2 |= find_unique_square(temp_table[i-1], main_table, i);
                        }
                        printf("now :\n");
                        print_table(main_table);
                        changed3 |= changed2;
                    } while(changed2);

                    if (!changed3)
                    {
                        if(find_unique_possibility(temp_table, main_table) == 0)
                        {
                            printf("stuck :\n");
                            print_table(main_table);
                            exit(0);
                        }
                    }
                }
            }
            test = 1;
            changed = 0;
        }
        printf("now :\n");
        print_table(main_table);
    }
    printf("now :\n");
    print_table(main_table);
    fflush(stdout);
    return 0;
}


