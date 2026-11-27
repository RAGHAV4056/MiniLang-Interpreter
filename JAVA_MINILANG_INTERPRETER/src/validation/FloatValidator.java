package validation;
public class FloatValidator implements Validatable
	{public boolean validate(String value)
    	{try
        	{Float.parseFloat(value);
             return value.contains(".");}
         catch(NumberFormatException e)
        	{return false;}}}