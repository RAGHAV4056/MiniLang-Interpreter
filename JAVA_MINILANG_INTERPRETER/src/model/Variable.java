package model;
public class Variable implements Displayable
	{public String datatype;
     public Object value;
     public Variable(String d, Object v)
     	{datatype = d;
         value = v;}
     public void display()
     	{System.out.println(value);}}